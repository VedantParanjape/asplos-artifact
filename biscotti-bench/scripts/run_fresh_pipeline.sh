#!/bin/bash
# Full fresh pipeline for the BISCOTTI (modified) coyote, chained end to end:
#   1. COMPILE  : build_suite_overnight.sh  (all suites, hoisted + baseline,
#                 1h/kernel timeout) -> biscotti-bench/suite-build-artifacts/
#   2. CONSOLIDATE (done inside step 1): suite-build-artifacts/compile-stats-<TS>.tsv
#   3. RUNTIME  : run_suite_benchmarks.sh  (reps=20, pinned) over the artifacts
#                 just built -> run-suite-logs-suite-build-artifacts-<TS>/results.tsv
#
# Runtime runs only after compile finishes (it reads the freshly built output/).
#
# Dry run (prints the full plan, runs nothing):
#   DRY_RUN=1 ./scripts/run_fresh_pipeline.sh
# Real run (background + tee):
#   nohup ./scripts/run_fresh_pipeline.sh > fresh-pipeline-$(date +%Y%m%d-%H%M%S).out 2>&1 &
set -u
HEIR=/local/scratch/a/paranjav/biscotti/heir
BENCH="$HEIR/biscotti-bench"
cd "$BENCH"
DRY_RUN="${DRY_RUN:-0}"

echo "######################## STEP 1+2: COMPILE + CONSOLIDATE ########################"
DRY_RUN="$DRY_RUN" ./scripts/build_suite_overnight.sh
rc=$?
if [ "$rc" -ne 0 ]; then
  echo "compile stage exited rc=$rc -- aborting before runtime." >&2
  exit "$rc"
fi

echo
echo "######################## STEP 3: RUNTIME BENCHMARKS ########################"
if [ "$DRY_RUN" -eq 1 ]; then
  ./scripts/run_suite_benchmarks.sh --dry-run
else
  ./scripts/run_suite_benchmarks.sh
fi

echo
echo "######################## FRESH PIPELINE DONE ########################"
echo "compile stats: $(ls -t "$BENCH"/suite-build-artifacts/compile-stats-*.tsv 2>/dev/null | head -1)"
echo "runtime results: $(ls -dt "$BENCH"/run-suite-logs-suite-build-artifacts-2* 2>/dev/null | head -1)/results.tsv"
