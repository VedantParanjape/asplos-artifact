#!/bin/bash
# Run-suite benchmark harness (measure, not build).
#
# For every kernel that successfully built into suite-build-artifacts/, this:
#   1. STAGES it   : copies suite-build-artifacts/<suite>/output/<name>/{kernel.cpp,
#                    kernel.h,benchmark.cpp} -> benchmarks/<suite>/output/<name>/
#                    (bazel/run.sh only read from benchmarks/, not the artifact tree).
#   2. BUILDS it   : bazel build -c opt //biscotti-bench/benchmarks/<suite>:bench_<name>
#   3. RUNS it PINNED and collects statistics from CPU time:
#        OMP_NUM_THREADS=<OMP> numactl --physcpubind=<CORES> --membind=<NODE> \
#          <bench_bin> --benchmark_repetitions=<REPS> \
#                      --benchmark_report_aggregates_only=true \
#                      --benchmark_format=json --benchmark_out=<json>
#      then reports mean / stddev / cv and the 95% CI (mean +- t*stddev/sqrt(N)).
#
# WHY pinned + fixed threads + CPU time (see the tuning experiments):
#   - OpenFHE uses OpenMP; unbounded it spawns one thread per core (128), which on
#     a loaded box thrashes and makes wall-clock noisy (cv up to ~16%). Fixing the
#     thread count + pinning cores collapses cv to ~0.5% and makes real == CPU.
#   - This machine is shared (load can be high) and single-NUMA (membind is a
#     no-op but harmless). Wall-clock is contaminated by other jobs, so we key the
#     CI off CPU time, which stayed stable across every experiment.
#   - reps=20 gives a tight 95% CI (~+-0.1%); more is diminishing returns (1/sqrt N).
#
# The binary is invoked DIRECTLY (bazel-bin/...), NOT via `bazel run`, because
# bazel run strips OMP_NUM_THREADS / cpu affinity from the child.
#
# PREREQUISITE (correctness): the reference in each suite must reduce results into
# balanced form mod the plaintext modulus (t=65537), or kernels whose true output
# exceeds t/2 SkipWithError (reported here as FAIL_RUN) even though they are
# correct mod t. Done for mm; det/dot/conv still need it (argmax returns 0/1 so is
# fine). Fix those before trusting their timings.
#
#   Dry run (prints plan, runs nothing):
#       ./scripts/run_suite_benchmarks.sh --dry-run
#   Real run (background + tee):
#       nohup ./scripts/run_suite_benchmarks.sh > run-suite.out 2>&1 &

set -u

HEIR=/local/scratch/a/paranjav/biscotti/heir
BENCH="$HEIR/biscotti-bench"
# Which compiled-artifact tree to run. Override to run the vanilla-coyote build:
#   ART=$BENCH/suite-build-artifacts-vanilla ./scripts/run_suite_benchmarks.sh
ART="${ART:-$BENCH/suite-build-artifacts}"
export COYOTE_BISCOTTI_DIR="$HEIR/lib/Transforms/CoyoteVectorizer/coyote"
export COYOTE_VANILLA_DIR="$HEIR/lib/Transforms/CoyoteVectorizer/coyote-vanilla"

# ---- tuned benchmarking config ----
REPS=20                 # repetitions -> 95% CI width (1/sqrt(N))
OMP=8                   # fixed OpenMP thread count (reproducible parallelism)
PIN_CORES="0-7"         # cpu affinity (must match OMP count)
MEMBIND="0"             # single NUMA node here; no-op but explicit
BAZEL_MODE=opt          # never build without -c opt
# t-value (two-sided 95%) by degrees of freedom = REPS-1; falls back to 1.96.
declare -A TVAL=( [4]=2.776 [9]=2.262 [14]=2.145 [19]=2.093 [29]=2.045 [49]=2.010 )

DRY=0
[ "${1:-}" = "--dry-run" ] && DRY=1

# numactl (provided by the user's source-numactl helper). Source with set -u
# OFF: the helper (Lmod init) references unset vars, which under set -u would
# abort this whole script.
set +u
source /local/scratch/a/paranjav/numactl/source-numactl.sh >/dev/null 2>&1
set -u
NUMACTL="$(command -v numactl || true)"

TS=$(date +%Y%m%d-%H%M%S)
# Tag the log dir with the artifact tree so biscotti vs vanilla runs are distinct.
LOGDIR="$BENCH/run-suite-logs-$(basename "$ART")-$TS"
RESULTS="$LOGDIR/results.tsv"
SUMMARY="$LOGDIR/summary.txt"
JSONDIR="$LOGDIR/json"

log() { echo "$(date +%H:%M:%S)  $*" | tee -a "$SUMMARY"; }

# suites, and the order kernels run in (small -> large, cosmetic here)
SUITES="argmax conv det dot mm"

# Compute "mean +- half" for a (mean,stddev) pair over N samples.
ci_half() {  # args: stddev N
  local sd="$1" n="$2" df=$(( $2 - 1 ))
  local t="${TVAL[$df]:-1.96}"
  awk -v sd="$sd" -v n="$n" -v t="$t" 'BEGIN{ printf "%.4f", t*sd/sqrt(n) }'
}

if [ "$DRY" -eq 1 ]; then
  echo "==================== DRY RUN (nothing is executed) ===================="
else
  mkdir -p "$LOGDIR" "$JSONDIR"
  printf "suite\tkernel\tstatus\tmean_cpu_ms\tstddev_ms\tcv_pct\tci95_half_ms\treps\n" > "$RESULTS"
fi

echo "config: REPS=$REPS  OMP=$OMP  cores=$PIN_CORES  membind=$MEMBIND  metric=CPU-time"
echo "numactl: ${NUMACTL:-<not found -> will fall back to taskset>}"
echo "artifacts source: $ART"
[ "$DRY" -eq 0 ] && echo "logs: $LOGDIR"
echo

START=$(date +%s)
for suite in $SUITES; do
  outdir="$ART/$suite/output"
  [ -d "$outdir" ] || continue
  for name in $(ls "$outdir" 2>/dev/null | sort); do
    src="$outdir/$name"
    [ -f "$src/kernel.cpp" ] || continue
    dst="$BENCH/benchmarks/$suite/output/$name"
    target="//biscotti-bench/benchmarks/$suite:bench_$name"
    binrel="bazel-bin/biscotti-bench/benchmarks/$suite/bench_$name"
    json="$JSONDIR/${suite}_${name}.json"

    pin=(env "OMP_NUM_THREADS=$OMP")
    if [ -n "$NUMACTL" ]; then
      pin+=("$NUMACTL" "--physcpubind=$PIN_CORES" "--membind=$MEMBIND")
    else
      pin+=(taskset -c "$PIN_CORES")
    fi

    if [ "$DRY" -eq 1 ]; then
      echo "── $suite/$name"
      echo "   stage : cp $src/{kernel.cpp,kernel.h,benchmark.cpp} -> $dst/"
      echo "   build : bazel build -c $BAZEL_MODE $target"
      echo "   run   : ${pin[*]} $binrel \\"
      echo "             --benchmark_repetitions=$REPS --benchmark_report_aggregates_only=true \\"
      echo "             --benchmark_format=json --benchmark_out=$json"
      continue
    fi

    log "STAGE+BUILD  $suite/$name"
    mkdir -p "$dst"
    cp "$src"/kernel.cpp "$src"/kernel.h "$src"/benchmark.cpp "$dst"/ 2>/dev/null

    ( cd "$HEIR" && bazel build "-c" "$BAZEL_MODE" "$target" ) \
        > "$LOGDIR/${suite}_${name}.build.log" 2>&1
    if [ $? -ne 0 ]; then
      log "FAIL_BUILD   $suite/$name  [see ${suite}_${name}.build.log]"
      printf "%s\t%s\tFAIL_BUILD\t\t\t\t\t%d\n" "$suite" "$name" "$REPS" >> "$RESULTS"
      continue
    fi

    log "RUN          $suite/$name  (reps=$REPS, pinned)"
    ( cd "$HEIR" && "${pin[@]}" "$binrel" \
        --benchmark_repetitions="$REPS" \
        --benchmark_report_aggregates_only=true \
        --benchmark_format=json --benchmark_out="$json" ) \
        > "$LOGDIR/${suite}_${name}.run.log" 2>&1
    rc=$?

    # Pull CPU-time mean/stddev from the JSON aggregates.
    read -r mean sd <<<"$(python3 - "$json" <<'PY'
import json,sys
try:
    d=json.load(open(sys.argv[1]))
except Exception:
    print(""); sys.exit()
m=sd=None
for b in d.get("benchmarks",[]):
    n=b.get("name","")
    if n.endswith("_mean"):   m=b.get("cpu_time")
    if n.endswith("_stddev"): sd=b.get("cpu_time")
print(f"{m} {sd}" if m is not None and sd is not None else "")
PY
)"
    if [ -z "${mean:-}" ]; then
      # No aggregates -> the kernel SkipWithError'd (decrypt mismatch) or crashed.
      log "FAIL_RUN     $suite/$name  (rc=$rc; no timing -> likely correctness/representation)"
      printf "%s\t%s\tFAIL_RUN\t\t\t\t\t%d\n" "$suite" "$name" "$REPS" >> "$RESULTS"
      continue
    fi
    cv=$(awk -v m="$mean" -v s="$sd" 'BEGIN{ printf "%.2f", (m>0)?100*s/m:0 }')
    half=$(ci_half "$sd" "$REPS")
    log "OK           $suite/$name  ${mean} ms  +-${half} (95%CI)  cv=${cv}%"
    printf "%s\t%s\tOK\t%.4f\t%.4f\t%s\t%s\t%d\n" \
        "$suite" "$name" "$mean" "$sd" "$cv" "$half" "$REPS" >> "$RESULTS"
  done
done

END=$(date +%s)
if [ "$DRY" -eq 1 ]; then
  echo
  echo "==================== END DRY RUN ===================="
else
  log "=== DONE  total=$(( (END-START)/60 )) min ==="
  echo
  echo "results: $RESULTS"
  echo "summary: $SUMMARY"
fi
