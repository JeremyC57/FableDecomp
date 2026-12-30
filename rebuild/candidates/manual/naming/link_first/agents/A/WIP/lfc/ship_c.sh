#!/bin/bash
# ship_c.sh KIT [dry]: ship one account-C kit from agents/C/kits through A's queue, as ship_b.sh does for account B (stub gate, GATES_PASS, A's in-flight rows, then ship.sh with tag c).
S=${S:?}; K=$1; W=$S/wt_coord; KD=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
cd $W; git fetch -q origin FullDecomp; git merge-base --is-ancestor HEAD FETCH_HEAD && git checkout -q --detach FETCH_HEAD
[ -d "$KD" ] || { echo "no C kit $KD"; exit 1; }
G=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
[ -e $KD/WITHDRAWN.md ] && { echo "REFUSED: $K is withdrawn by C (WITHDRAWN.md)"; exit 1; }
cmp -s $KD/land_check.sh $G/land_check.stub.sh || cmp -s $KD/land_check.sh $G/land_check.sh || { echo "REFUSED: $K land_check.sh is not A's stub"; exit 1; }
# (2026-12-30, owner: "Allow one full check") a kit may come with the builder's run of the same script (LAND_BUILDER=1: every step up to 6b, tracker, size guard) in place of the
# full gate, which then runs once, at landing. The run must be the last thing in the log and must be of these very stage files; ship.sh marks the kit ONE_GATE.
if ! grep -q "_GATES_PASS" $KD/logs/land_check.log 2>/dev/null; then
  fp=$(tail -1 $KD/logs/land_check.log 2>/dev/null | sed -nE "s/^KIT_${K^^}_BUILDER_PASS ([0-9a-f]{40})$/\1/p"); [ -n "$fp" ] || { echo "REFUSED: neither GATES_PASS in $K's log nor BUILDER_PASS at its end"; exit 1; }
  [ "$fp" = "$(tail -n +2 $KD/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40)" ] || { echo "REFUSED: $K's BUILDER_PASS is of another stage"; exit 1; }
  sb=$(tail -n +2 $KD/FILES.tsv | while IFS=$'\t' read -r p h n l k o; do [ "$k" = delete ] || [ "$(sha1sum < $KD/stage/$p | cut -c1-40)" = "$h" ] || echo "$p"; done); [ -z "$sb" ] || { echo "REFUSED: $K's stage is not its FILES.tsv: $(echo $sb | cut -c1-300)"; exit 1; }
  grep -q "^KIT_${K^^}_PRECHECK_PASS" $KD/logs/precheck.log 2>/dev/null || { echo "REFUSED: no PRECHECK_PASS in $K's logs/precheck.log"; exit 1; }
  # step 6b's reading: ship.sh does not ask a ONE_GATE kit for the unused-copies count (unused_only), so it is asked here, in its words
  ns=$(grep -h "new-self check" $KD/logs/land_check.log | tail -1); d=$(echo "$ns" | grep -oE '[0-9]+ define the self' | cut -d' ' -f1); i=$(echo "$ns" | grep -oE '[0-9]+ identical pick-any' | cut -d' ' -f1); o=$(echo "$ns" | grep -oE '[0-9]+ pre-existing outside copies' | cut -d' ' -f1)
  if [ "${d:-0}" != "${i:-0}" ]; then
    [ "$SHIP_UNUSED_OK" = 1 ] && [ -s $KD/DIFFCOPY_OK.txt ] && [ ! -s $KD/DIFFCOPY_REF.tsv ] && echo "$ns" | grep -q ', 0 T3 pick-any debt' && [ "$d" -eq $((${i:-0} + ${o:-0})) ] || { echo "STOP: $K: 6b reads ${d:-0} definers, ${i:-0} identical, ${o:-0} pre-existing outside copies; after review SHIP_UNUSED_OK=1 passes when the sum is right and nothing uses them"; [ "$2" = dry ] || exit 1; }; fi
fi
rows=$(cut -f1 $KD/FILES.tsv | grep -oiE '_[0-9a-f]{8}(_test)?\.cpp$' | tr 'A-F' 'a-f' | sed -E 's/^_//; s/(_test)?\.cpp$//' | sort -u); [ -n "$rows" ] || { [ -s $KD/ROWS.txt ] || cut -f1 $KD/FILES.tsv | grep -q '^rebuild/src/' || ! cut -f1 $KD/FILES.tsv | grep -q '^rebuild/include/' ; } && [ -z "$rows" ] && { echo "REFUSED: no rows parsed from $K's FILES.tsv and it is no header-only kit"; exit 1; }
for f in $S/p7_inflight/*.txt; do hit=$(for r in $rows; do grep -qix "$r" $f && echo $r; done); [ -n "$hit" ] && { echo "REFUSED: $K rows in A's in-flight $(basename $f): $hit"; exit 1; }; done
for r in $rows; do grep -qix "$r" $S/hp_samples/active.txt || echo $r >> $S/hp_samples/active.txt; done
rm -rf "$S/codex_review/kits/${K:?}"; cp -r $KD $S/codex_review/kits/$K
[ "$2" = check ] && { echo "CHECKS_OK $K rows: $(echo $rows)"; exit 0; }
bash $S/lfc/ship.sh $K rebuild/candidates/manual/pending/2026-12-23_c c "land: queue $K (account C kit), $(head -1 $KD/README.md | sed 's/^# *//' | cut -c1-150)" $2
