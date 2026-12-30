#!/bin/bash
# Biscotti artifact evaluation driver.
#
#   ./run-evaluation.sh <small|medium|large|all>
#
# For every kernel in the chosen preset this:
#   1. COMPILES it through HEIR for each configuration, by calling
#      biscotti-bench/scripts/build.sh, and records the compile time and the
#      homomorphic-op counts (ct-ct muls, adds, subs, rotations) build.sh emits:
#        Biscotti           (default / --threshold=8 for det) -> bench_<kernel>
#        Baseline           (--baseline, fully inlined, modified Coyote)
#                                                              -> bench_<kernel>_baseline
#        Baseline (stock)   (--baseline-vanilla, fully inlined, stock Coyote;
#                            the §5.3 ablation)                -> bench_<kernel>_baseline_vanilla
#   2. RUNS each config pinned (numactl, 8 OMP threads, single NUMA node) with a
#      fixed repetition count, for a tight 95% CI, collecting google-benchmark JSON.
#   3. Writes results/results.tsv + results/compiletime.tsv, then regenerates the
#      paper's tables/figures via the table-*.py / plot-*.py scripts.
#
# The per-compile timeout defaults to 3600s, matching the paper; the largest
# fully-inlined baselines exceed it and are reported as TIMEOUT (the paper's
# cross marks), since a fully-inlined program is a single intractable scheduling
# node. That non-completion is itself a result.
#
# Benchmark families and sizes below are exactly those evaluated in the paper
# (Section 6). Edit the preset lists to run a subset.
#
# Env overrides: REPS, OMP, PIN_CORES, COMPILE_TIMEOUT, BAZEL_MODE.

set -uo pipefail

PRESET="${1:-}"
case "$PRESET" in
  small|medium|large|all) ;;
  *) echo "usage: $0 <small|medium|large|all>" >&2; exit 1 ;;
esac

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
HEIR_ROOT="${HEIR_ROOT:-$SCRIPT_DIR}"
BENCH="$HEIR_ROOT/biscotti-bench"
BUILD_SH="$BENCH/scripts/build.sh"
PREP_SH="$BENCH/scripts/prep.sh"
RESULTS_DIR="$HEIR_ROOT/results"
PYTHON="${PYTHON:-python3}"

# ---- benchmarking config (mirrors the paper's experimental setup) ----
REPS="${REPS:-20}"                 # repetitions -> tight 95% CI
OMP="${OMP:-8}"                    # fixed OpenMP thread count
PIN_CORES="${PIN_CORES:-0-7}"      # cpu affinity, must match OMP count
COMPILE_TIMEOUT="${COMPILE_TIMEOUT:-3600}"   # per-compile wall cap (s), as in the paper
BAZEL_MODE="${BAZEL_MODE:-opt}"
export BAZEL_MODE

# ---- Table-1 / runtime set (compile + run, all three configs) ----
# Tiered by compile cost so `small` finishes quickly. These are the RQ1 sizes
# whose runtime, compile time and HE-op counts feed Table 1 and the runtime
# figure.
SMALL=(  mm/mm4x4 mm/mm6x6_2x2 conv/conv_4 dot/dot_48 det/det_3 argmax/argmax_7 )
MEDIUM=( mm/mm8x8 mm/mm6x6_3x3 conv/conv_6 dot/dot_96 det/det_4 argmax/argmax_8 )
LARGE=(  mm/mm16x16           conv/conv_10 dot/dot_192 det/det_5 argmax/argmax_9 )

# ---- scalability sweep (compile-only; the extra sizes the RQ2 figure plots) ----
# The scalability figure needs only compile time, so these are compiled (hoisted
# + baseline) but not run -- which also avoids regenerating the kernels that
# needed manual edits to their emitted C++ to run. Included only in `all`.
SWEEP=(
  conv/conv_3 conv/conv_18 conv/conv_34 conv/conv_66 conv/conv_130
  dot/dot_3 dot/dot_6 dot/dot_12 dot/dot_24 dot/dot_384 dot/dot_768 dot/dot_1536 dot/dot_3072
  argmax/argmax_4 argmax/argmax_5 argmax/argmax_6 argmax/argmax_10 argmax/argmax_11 argmax/argmax_12 argmax/argmax_16 argmax/argmax_32 argmax/argmax_64 argmax/argmax_128 argmax/argmax_256
  mm/mm32x32
)

SWEEP_KERNELS=()
case "$PRESET" in
  small)  KERNELS=( "${SMALL[@]}" ) ;;
  medium) KERNELS=( "${MEDIUM[@]}" ) ;;
  large)  KERNELS=( "${LARGE[@]}" ) ;;
  all)    KERNELS=( "${SMALL[@]}" "${MEDIUM[@]}" "${LARGE[@]}" ); SWEEP_KERNELS=( "${SWEEP[@]}" ) ;;
esac

# shellcheck disable=SC1090
source "$HEIR_ROOT/setup.sh"

mkdir -p "$RESULTS_DIR"
RES_TSV="$RESULTS_DIR/results.tsv"
CT_TSV="$RESULTS_DIR/compiletime.tsv"
LOGDIR="$RESULTS_DIR/logs"
JSONDIR="$RESULTS_DIR/json"
mkdir -p "$LOGDIR" "$JSONDIR"
printf "suite\tkernel\tvariant\tstatus\tmuls\tadds\tsubs\trots\tmean_ms\tstddev_ms\tcv_pct\treps\n" > "$RES_TSV"
printf "suite\tkernel\tvariant\tstatus\tcompile_s\n" > "$CT_TSV"

NUMACTL="$(command -v numactl || true)"

# Register the _baseline_vanilla cc_binary targets (idempotent).
( cd "$BENCH" && "$PREP_SH" >/dev/null 2>&1 ) || true

# Pre-build the heir tools once so the first kernel's timing excludes it.
echo "=== pre-building heir tools (-c $BAZEL_MODE) ==="
( cd "$HEIR_ROOT" && bazel build -c "$BAZEL_MODE" //tools:heir-opt //tools:heir-translate ) \
  || { echo "error: heir tools failed to build; aborting." >&2; exit 1; }

compile_time_of() {  # suite kernel suffix -> seconds (or empty)
  local ct="$BENCH/benchmarks/$1/build/$2$3/compile-timing.txt"
  [[ -f "$ct" ]] || return 0
  awk '/^== TOTAL pipeline ==/{f=1} f&&/wall_seconds/{print $2; exit}' "$ct"
}

# Emit "muls adds subs rots" from the heops file build.sh wrote (or blanks).
he_ops_of() {  # suite kernel suffix
  local f="$BENCH/benchmarks/$1/build/$2$3/$2-heops.txt"
  if [[ -f "$f" ]]; then
    awk '
      /^ct_ct_muls/{m=$2} /^adds/{a=$2} /^subs/{s=$2} /^rotations/{r=$2}
      END{printf "%s %s %s %s", m, a, s, r}' "$f"
  else
    printf " "
  fi
}

run_variant() {  # suite kernel build_flag suffix label [compile_only]
  local suite="$1" kernel="$2" flag="$3" suffix="$4" label="$5" compile_only="${6:-0}"
  local tag="$suite/$kernel [$label]"
  local target="//biscotti-bench/benchmarks/$suite:bench_${kernel}${suffix}"
  local binrel="bazel-bin/biscotti-bench/benchmarks/$suite/bench_${kernel}${suffix}"
  local json="$JSONDIR/${suite}_${kernel}${suffix}.json"
  local clog="$LOGDIR/${suite}_${kernel}${suffix}.compile.log"
  local rlog="$LOGDIR/${suite}_${kernel}${suffix}.run.log"

  echo "=================================================================="
  echo ">>> $tag  (compile cap ${COMPILE_TIMEOUT}s)"

  # ---- compile (HEIR -> OpenFHE C++ triple) ----
  local rc=0
  timeout -k 30 "$COMPILE_TIMEOUT" "$BUILD_SH" $flag "$suite" "$kernel" >"$clog" 2>&1 || rc=$?
  local cs; cs="$(compile_time_of "$suite" "$kernel" "$suffix")"
  local ops; ops="$(he_ops_of "$suite" "$kernel" "$suffix")"
  read -r muls adds subs rots <<<"$ops"
  if [[ $rc -eq 124 || $rc -eq 137 ]]; then
    echo "    TIMEOUT (compile): $tag  (cross in the paper)"
    printf "%s\t%s\t%s\tTIMEOUT\t\n" "$suite" "$kernel" "$label" >> "$CT_TSV"
    printf "%s\t%s\t%s\tTIMEOUT\t\t\t\t\t\t\t\t%d\n" "$suite" "$kernel" "$label" "$REPS" >> "$RES_TSV"
    return
  elif [[ $rc -ne 0 ]]; then
    echo "    FAIL (compile): $tag  (rc=$rc; see $(basename "$clog"))"
    printf "%s\t%s\t%s\tFAIL_COMPILE\t%s\n" "$suite" "$kernel" "$label" "${cs:-}" >> "$CT_TSV"
    printf "%s\t%s\t%s\tFAIL_COMPILE\t\t\t\t\t\t\t\t%d\n" "$suite" "$kernel" "$label" "$REPS" >> "$RES_TSV"
    return
  fi
  printf "%s\t%s\t%s\tOK\t%s\n" "$suite" "$kernel" "$label" "${cs:-}" >> "$CT_TSV"
  echo "    compiled (${cs:-?}s): muls=${muls:-?} adds=${adds:-?} subs=${subs:-?} rots=${rots:-?}"

  # Scalability-sweep kernels are compiled only (the RQ2 figure needs compile
  # time, not runtime), which also avoids regenerating the kernels that needed
  # manual edits to their emitted C++ to run. Record and stop before the run.
  if [[ "$compile_only" == "1" ]]; then
    printf "%s\t%s\t%s\tCOMPILE_ONLY\t%s\t%s\t%s\t%s\t\t\t\t%d\n" \
      "$suite" "$kernel" "$label" "${muls:-}" "${adds:-}" "${subs:-}" "${rots:-}" "$REPS" >> "$RES_TSV"
    return
  fi

  # ---- build the benchmark binary (pulls OpenFHE via bazel on first run) ----
  if ! ( cd "$HEIR_ROOT" && bazel build -c "$BAZEL_MODE" "$target" ) >>"$clog" 2>&1; then
    echo "    FAIL (bazel bench build): $tag"
    printf "%s\t%s\t%s\tFAIL_BUILD\t%s\t%s\t%s\t%s\t\t\t\t%d\n" \
      "$suite" "$kernel" "$label" "${muls:-}" "${adds:-}" "${subs:-}" "${rots:-}" "$REPS" >> "$RES_TSV"
    return
  fi

  # ---- run, pinned, fixed threads, google-benchmark JSON ----
  local pin=( env "OMP_NUM_THREADS=$OMP" )
  if [[ -n "$NUMACTL" ]]; then pin+=( "$NUMACTL" "--physcpubind=$PIN_CORES" "--membind=0" )
  else pin+=( taskset -c "$PIN_CORES" ); fi

  ( cd "$HEIR_ROOT" && "${pin[@]}" "$binrel" \
      --benchmark_repetitions="$REPS" \
      --benchmark_report_aggregates_only=true \
      --benchmark_format=json --benchmark_out="$json" ) >"$rlog" 2>&1 || true

  read -r mean sd <<<"$("$PYTHON" - "$json" <<'PY'
import json,sys
try: d=json.load(open(sys.argv[1]))
except Exception: print(""); sys.exit()
m=sd=None
for b in d.get("benchmarks",[]):
    n=b.get("name","")
    if n.endswith("_mean"):   m=b.get("real_time")
    if n.endswith("_stddev"): sd=b.get("real_time")
if m is not None and sd is not None:
    unit=d["benchmarks"][0].get("time_unit","ns")
    f={"ns":1e-6,"us":1e-3,"ms":1.0,"s":1e3}.get(unit,1e-6)
    print(f"{m*f} {sd*f}")
else:
    print("")
PY
)"
  if [[ -z "${mean:-}" ]]; then
    echo "    FAIL (run): $tag  (no timing -> likely decrypt mismatch / crash)"
    printf "%s\t%s\t%s\tFAIL_RUN\t%s\t%s\t%s\t%s\t\t\t\t%d\n" \
      "$suite" "$kernel" "$label" "${muls:-}" "${adds:-}" "${subs:-}" "${rots:-}" "$REPS" >> "$RES_TSV"
    return
  fi
  local cv; cv="$(awk -v m="$mean" -v s="$sd" 'BEGIN{printf "%.2f",(m>0)?100*s/m:0}')"
  echo "    ran: ${mean} ms  cv=${cv}%"
  printf "%s\t%s\t%s\tOK\t%s\t%s\t%s\t%s\t%.4f\t%.4f\t%s\t%d\n" \
    "$suite" "$kernel" "$label" "${muls:-}" "${adds:-}" "${subs:-}" "${rots:-}" "$mean" "$sd" "$cv" "$REPS" >> "$RES_TSV"
}

START=$(date +%s)
for sk in "${KERNELS[@]}"; do
  suite="${sk%%/*}"; kernel="${sk##*/}"
  # The determinant benchmarks use a smaller inlining threshold of 8 rather than
  # the default of 100 (paper, Section 6.1 / RQ3); every other family uses the
  # default, which build.sh applies when no --threshold is given.
  hoisted_flag=""
  [[ "$suite" == "det" ]] && hoisted_flag="--threshold=8"
  run_variant "$suite" "$kernel" "$hoisted_flag"      ""                  "biscotti"
  run_variant "$suite" "$kernel" "--baseline"         "_baseline"         "baseline"
  run_variant "$suite" "$kernel" "--baseline-vanilla" "_baseline_vanilla" "baseline-stock"
done

# Scalability sweep: compile-only, hoisted + baseline, for the RQ2 compile-time
# curve. Baselines on the biggest sizes hit the 3600s cap and are recorded as
# TIMEOUT (the paper's crosses).
for sk in "${SWEEP_KERNELS[@]}"; do
  suite="${sk%%/*}"; kernel="${sk##*/}"
  hoisted_flag=""
  [[ "$suite" == "det" ]] && hoisted_flag="--threshold=8"
  run_variant "$suite" "$kernel" "$hoisted_flag" ""          "biscotti" 1
  run_variant "$suite" "$kernel" "--baseline"    "_baseline" "baseline" 1
done
END=$(date +%s)
echo
echo "=== compile+run done in $(( (END-START)/60 )) min ==="

# ---- tables + figure ----
echo "=== generating tables and figure into results/ ==="
"$PYTHON" "$HEIR_ROOT/table-speedup.py"     "$RES_TSV" || true
"$PYTHON" "$HEIR_ROOT/table-compiletime.py" "$CT_TSV"  || true
"$PYTHON" "$HEIR_ROOT/plot-speedup.py"      "$RES_TSV" || true

echo
echo "results written to: $RESULTS_DIR"
ls -1 "$RESULTS_DIR"/*.csv "$RESULTS_DIR"/*.pdf 2>/dev/null || true
