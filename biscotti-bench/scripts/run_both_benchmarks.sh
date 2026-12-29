#!/bin/bash
# Run the suite benchmarks for BOTH compiled-artifact trees, sequentially.
# Non-vanilla (biscotti coyote) first, then vanilla coyote.
#
# Sequential is required: both stage into benchmarks/<suite>/output/<name> and
# rebuild the same bench_<name> targets, so running them in parallel would
# clobber each other. Each run writes its own tagged log dir:
#   run-suite-logs-suite-build-artifacts-<TS>/          (biscotti)
#   run-suite-logs-suite-build-artifacts-vanilla-<TS>/  (vanilla)
#
# Launch (background + tee):
#   nohup ./scripts/run_both_benchmarks.sh > run-both-$(date +%Y%m%d-%H%M%S).out 2>&1 &
set -u
HEIR=/local/scratch/a/paranjav/biscotti/heir
BENCH="$HEIR/biscotti-bench"
cd "$BENCH"

echo "######################## BISCOTTI (normal coyote) ########################"
ART="$BENCH/suite-build-artifacts" ./scripts/run_suite_benchmarks.sh

echo
echo "######################## VANILLA (upstream coyote) #######################"
ART="$BENCH/suite-build-artifacts-vanilla" ./scripts/run_suite_benchmarks.sh

echo
echo "######################## BOTH RUNS DONE ########################"
echo "biscotti results: $(ls -d "$BENCH"/run-suite-logs-suite-build-artifacts-2* 2>/dev/null | tail -1)/results.tsv"
echo "vanilla results:  $(ls -d "$BENCH"/run-suite-logs-suite-build-artifacts-vanilla-2* 2>/dev/null | tail -1)/results.tsv"
