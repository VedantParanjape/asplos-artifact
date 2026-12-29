#!/bin/bash
# Consolidate per-kernel compile artifacts into a single TSV.
#
#   Usage: consolidate_compile_stats.sh <artifact-tree-dir> <out.tsv>
#   e.g.   consolidate_compile_stats.sh suite-build-artifacts suite-build-artifacts/compile-stats.tsv
#
# Columns: suite kernel node_thr compile_total_s parsed_instrs ct_ct_muls adds subs rotations
#  - compile_total_s : total pipeline wall seconds (NA if the build timed out).
#  - parsed_instrs   : fully-inlined circuit size, taken from the BASELINE's single
#                      "Parsed N instructions" line (one coyote node = whole circuit).
#                      Hoisted rows inherit their baseline's size (same circuit). NA if
#                      no baseline was built for that kernel (e.g. conv_18, mm16x16).
#  - ct_ct_muls/adds/subs/rotations : from <stem>-heops.txt (ct-ct only for muls;
#                      rotations = tensor_ext.rotate count). NA if the build timed out.
set -u
TREE="$1"; OUT="$2"
printf "suite\tkernel\tnode_thr\tcompile_total_s\tparsed_instrs\tct_ct_muls\tadds\tsubs\trotations\n" > "$OUT"
for suite in argmax conv det dot mm; do
  for d in "$TREE/$suite/build/"*/; do
    [ -d "$d" ] || continue
    kernel=$(basename "$d")
    tf="$d/compile-timing.txt"
    hf=$(ls "$d"/*-heops.txt 2>/dev/null | head -1)
    # node threshold
    thr=$(grep -m1 'node-threshold:' "$tf" 2>/dev/null | sed 's/.*node-threshold: *//')
    [ -z "$thr" ] && thr="NA"
    # total compile wall seconds = the standalone "wall_seconds:" line (not per-step)
    total=$(grep -E '^wall_seconds:' "$tf" 2>/dev/null | tail -1 | sed 's/wall_seconds: *//')
    [ -z "$total" ] && total="NA"
    # circuit size from the BASELINE's single "Parsed N" (NA if no baseline built)
    parsed=""
    base_log="$TREE/$suite/build/${kernel%_baseline}_baseline/build.log"
    [ -f "$base_log" ] && parsed=$(grep -m1 -oE 'Parsed [0-9]+ instructions' "$base_log" | grep -oE '[0-9]+')
    [ -z "$parsed" ] && parsed="NA"
    if [ -n "$hf" ] && [ -f "$hf" ]; then
      muls=$(grep -m1 '^ct_ct_muls' "$hf" | awk '{print $2}')
      adds=$(grep -m1 '^adds'       "$hf" | awk '{print $2}')
      subs=$(grep -m1 '^subs'       "$hf" | awk '{print $2}')
      rots=$(grep -m1 '^rotations'  "$hf" | awk '{print $2}')
    else
      muls=NA; adds=NA; subs=NA; rots=NA
    fi
    printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n" \
      "$suite" "$kernel" "$thr" "$total" "$parsed" "$muls" "$adds" "$subs" "$rots" >> "$OUT"
  done
done
echo "wrote $OUT ($(($(wc -l < "$OUT")-1)) kernels)"
