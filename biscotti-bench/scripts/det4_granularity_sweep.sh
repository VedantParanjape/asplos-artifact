#!/bin/bash
# Granularity sweep for det_4: vary the RecursiveCallVectorization node-size
# threshold from fine-grained (8) up to fully inlined (-1), and for each record
#   - compile time (total + Coyote/Step-0)
#   - vectorized program: parsed instrs, muli/addi/rotate (from recursed.mlir)
#   - runtime (CPU-time mean + cv, pinned, reps=20)
#
# threshold semantics: it is the max node size that gets *inlined* rather than
# hoisted as a recursive call. Small threshold (8) => finest hoisting (smallest
# program); larger threshold => coarser => more inlined; -1 => fully inlined
# (the baseline). So the sweep walks from most-hoisted to fully-unrolled.
#
# Reuses scripts/build.sh (--threshold=T) for the emit and the standard pinned
# run (OMP_NUM_THREADS + numactl) for the timing, exactly like
# run_suite_benchmarks.sh. Compile artifacts go to a DEDICATED artifact/log tree;
# each threshold's kernel is then STAGED into benchmarks/<suite>/output/<name>
# before the bench build (required — the bench target reads from there, so without
# staging every threshold would time the same stale binary).
#
# Each emit gets its OWN TMPDIR so Coyote's /tmp/<counter> scratch cannot
# collide with a concurrently-running build (e.g. conv_10 baseline). Even so,
# DO NOT run this while another Coyote compile is active: CPU contention will
# bias the runtime measurements.
#
#   Dry run:  ./scripts/det4_granularity_sweep.sh --dry-run
#   Real:     nohup ./scripts/det4_granularity_sweep.sh > det4-sweep.out 2>&1 &

set -u
HEIR=/local/scratch/a/paranjav/biscotti/heir
BENCH="$HEIR/biscotti-bench"
export COYOTE_BISCOTTI_DIR="$HEIR/lib/Transforms/CoyoteVectorizer/coyote"

SUITE=det
KERNEL=det_4
STEP=8            # threshold increment
MAX_THR=256       # safety cap
REPS=20
OMP=8
PIN_CORES="0-7"
MEMBIND=0
BAZEL_MODE=opt

DRY=0
[ "${1:-}" = "--dry-run" ] && DRY=1

set +u
source /local/scratch/a/paranjav/numactl/source-numactl.sh >/dev/null 2>&1
set -u
NUMACTL="$(command -v numactl || true)"

TS=$(date +%Y%m%d-%H%M%S)
ROOT="$BENCH/det4-granularity-$TS"
ART="$ROOT/artifacts"
LOGDIR="$ROOT/logs"
RESULTS="$ROOT/results.tsv"
export BENCH_ARTIFACT_ROOT="$ART"

log() { echo "$(date +%H:%M:%S)  $*" | tee -a "$ROOT/summary.txt"; }

# pin prefix for the runtime measurement
pin=(env "OMP_NUM_THREADS=$OMP")
if [ -n "$NUMACTL" ]; then
  pin+=("$NUMACTL" "--physcpubind=$PIN_CORES" "--membind=$MEMBIND")
else
  pin+=(taskset -c "$PIN_CORES")
fi

# thresholds: 8,16,...,MAX_THR then -1 (fully inlined). We stop early once the
# parsed-instruction count stops growing (i.e. already fully inlined).
# -1 (fully inlined) FIRST, so we learn the target parsed count; then sweep
# 8,16,... and stop once a threshold's parsed reaches that baseline.
THRS=("-1")
t=$STEP
while [ "$t" -le "$MAX_THR" ]; do THRS+=("$t"); t=$((t+STEP)); done
# Override with an explicit, space-separated list (e.g. to zoom into transitions):
#   DET4_THRS="-1 80 84 88 350 375 400" ./scripts/det4_granularity_sweep.sh
[ -n "${DET4_THRS:-}" ] && THRS=($DET4_THRS)

echo "config: kernel=$SUITE/$KERNEL  thresholds={${THRS[*]}}  reps=$REPS  OMP=$OMP cores=$PIN_CORES"
echo "artifacts: $ART"
echo "results:   $RESULTS"
if [ "$DRY" -eq 1 ]; then
  echo "==================== DRY RUN (nothing executed) ===================="
  for T in "${THRS[@]}"; do
    flag="--threshold=$T"; [ "$T" = "-1" ] && flag="--baseline"
    tag="thr=$T"; [ "$T" = "-1" ] && tag="thr=-1 (fully inlined / --baseline)"
    echo "── $tag"
    echo "   emit : TMPDIR=<iso> ./scripts/build.sh $flag $SUITE $KERNEL"
    echo "   run  : ${pin[*]} bazel-bin/.../bench_${KERNEL}$([ "$T" = "-1" ] && echo _baseline) --benchmark_repetitions=$REPS"
  done
  echo "==================== END DRY RUN ===================="
  exit 0
fi

mkdir -p "$ART" "$LOGDIR"
printf "threshold\tcompile_total_s\tcoyote_s\tparsed\tmuli\taddi\trotate\truntime_ms\tcv_pct\tstatus\n" > "$RESULTS"

baseline_parsed=""
converged=0
for T in "${THRS[@]}"; do
  # once a positive threshold reaches full inlining, skip the rest.
  # (disabled when DET4_THRS is set -- an explicit list runs every entry.)
  if [ -z "${DET4_THRS:-}" ] && [ "$converged" -eq 1 ] && [ "$T" != "-1" ]; then
    log "SKIP   thr=$T  (already fully inlined)"; continue
  fi
  if [ "$T" = "-1" ]; then flag="--baseline"; variant="_baseline"; else flag="--threshold=$T"; variant=""; fi
  tag="thr=$T"
  export TMPDIR="$ROOT/tmp_${T#-}"; mkdir -p "$TMPDIR"

  log "EMIT   $tag"
  "$BENCH/scripts/build.sh" $flag "$SUITE" "$KERNEL" > "$LOGDIR/emit_thr${T}.log" 2>&1
  if [ $? -ne 0 ]; then
    log "FAIL_EMIT  $tag"
    printf "%s\tNA\tNA\tNA\tNA\tNA\tNA\tNA\tNA\tFAIL_EMIT\n" "$T" >> "$RESULTS"; continue
  fi

  bd="$ART/$SUITE/build/${KERNEL}${variant}"
  timef="$bd/compile-timing.txt"; rec=$(ls "$bd"/*-recursed.mlir 2>/dev/null | head -1)
  total=$(awk '/== TOTAL pipeline ==/{f=1} f&&/wall_seconds:/{print $2;f=0}' "$timef")
  coyote=$(awk '/== Step 0:/{f=1} f&&/wall_seconds \(incl/{print $NF;f=0}' "$timef")
  parsed=$(grep -oE '\[Python\] Parsed [0-9]+ instructions' "$bd/build.log" | grep -oE '[0-9]+' | paste -sd+ - | bc)
  mul=$(grep -oE 'arith\.muli' "$rec"|wc -l); add=$(( $(grep -oE 'arith\.addi' "$rec"|wc -l)+$(grep -oE 'arith\.subi' "$rec"|wc -l) )); rot=$(grep -oE 'tensor_ext\.rotate' "$rec"|wc -l)

  # STAGE this threshold's freshly-emitted kernel into benchmarks/ before building
  # the bench target. Without this, every positive threshold rebuilds the SAME
  # bench_${KERNEL} from whatever stale source already sits in benchmarks/, so the
  # runtime column is bogus (all thresholds report the same binary's time). The
  # bench target reads from benchmarks/<suite>/output/<name>, not the ART tree.
  stage_src="$ART/$SUITE/output/${KERNEL}${variant}"
  stage_dst="$BENCH/benchmarks/$SUITE/output/${KERNEL}${variant}"
  mkdir -p "$stage_dst"
  cp "$stage_src"/kernel.cpp "$stage_src"/kernel.h "$stage_src"/benchmark.cpp "$stage_dst"/ 2>/dev/null

  # build + pinned run
  target="//biscotti-bench/benchmarks/$SUITE:bench_${KERNEL}${variant}"
  bin="$HEIR/bazel-bin/biscotti-bench/benchmarks/$SUITE/bench_${KERNEL}${variant}"
  json="$LOGDIR/run_thr${T}.json"
  ( cd "$HEIR" && bazel build -c "$BAZEL_MODE" "$target" > "$LOGDIR/build_thr${T}.log" 2>&1 )
  if [ $? -ne 0 ]; then
    log "FAIL_BUILD $tag"
    printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\tNA\tNA\tFAIL_BUILD\n" "$T" "${total:-NA}" "${coyote:-NA}" "${parsed:-NA}" "$mul" "$add" "$rot" >> "$RESULTS"; continue
  fi
  ( cd "$HEIR" && "${pin[@]}" "$bin" --benchmark_repetitions="$REPS" \
      --benchmark_report_aggregates_only=true --benchmark_format=json \
      --benchmark_out="$json" > "$LOGDIR/run_thr${T}.log" 2>&1 )

  read -r rmean rcv <<<"$(python3 - "$json" <<'PY'
import json,sys
try: d=json.load(open(sys.argv[1]))
except Exception: print(""); sys.exit()
m=sd=None
for b in d.get("benchmarks",[]):
    n=b.get("name","")
    if n.endswith("_mean"): m=b.get("cpu_time")
    if n.endswith("_stddev"): sd=b.get("cpu_time")
print(f"{m:.4f} {100*sd/m:.2f}" if m else "")
PY
)"
  if [ -z "${rmean:-}" ]; then
    log "FAIL_RUN   $tag  (decrypt mismatch / no timing)  parsed=$parsed"
    printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\tNA\tNA\tFAIL_RUN\n" "$T" "${total:-NA}" "${coyote:-NA}" "${parsed:-NA}" "$mul" "$add" "$rot" >> "$RESULTS"
  else
    log "OK     $tag  compile=${total}s parsed=$parsed muli=$mul rot=$rot  runtime=${rmean}ms cv=${rcv}%"
    printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\tOK\n" "$T" "${total:-NA}" "${coyote:-NA}" "${parsed:-NA}" "$mul" "$add" "$rot" "$rmean" "$rcv" >> "$RESULTS"
  fi

  # -1 ran first: record the fully-inlined target. Positive thresholds stop
  # once their parsed count reaches that target (they now fully inline).
  if [ "$T" = "-1" ]; then
    baseline_parsed="${parsed:-0}"
    log "baseline (fully inlined) parsed=$baseline_parsed"
  elif [ -n "$baseline_parsed" ] && [ "$baseline_parsed" != "0" ] && \
       [ "${parsed:-0}" -ge "$baseline_parsed" ] 2>/dev/null; then
    log "FULLY INLINED at thr=$T (parsed=$parsed >= baseline=$baseline_parsed) -> stop"
    converged=1
  fi
done

log "=== DONE ==="
echo; echo "results: $RESULTS"
