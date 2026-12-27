#!/bin/bash
# ship_c.sh KIT [dry]: ship one account-C kit from agents/C/kits through A's queue, as ship_b.sh does for account B (stub gate, GATES_PASS, A's in-flight rows, then ship.sh with tag c).
S=${S:?}; K=$1; W=$S/wt_coord; KD=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
cd $W; git fetch -q origin FullDecomp; git merge-base --is-ancestor HEAD FETCH_HEAD && git checkout -q --detach FETCH_HEAD
[ -d "$KD" ] || { echo "no C kit $KD"; exit 1; }
G=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
[ -e $KD/WITHDRAWN.md ] && { echo "REFUSED: $K is withdrawn by C (WITHDRAWN.md)"; exit 1; }
cmp -s $KD/land_check.sh $G/land_check.stub.sh || cmp -s $KD/land_check.sh $G/land_check.sh || { echo "REFUSED: $K land_check.sh is not A's stub"; exit 1; }
grep -q "_GATES_PASS" $KD/logs/land_check.log 2>/dev/null || { echo "REFUSED: no GATES_PASS in $K's log"; exit 1; }
rows=$(cut -f1 $KD/FILES.tsv | grep -oiE '_[0-9a-f]{8}(_test)?\.cpp$' | tr 'A-F' 'a-f' | sed -E 's/^_//; s/(_test)?\.cpp$//' | sort -u); [ -n "$rows" ] || { [ -s $KD/ROWS.txt ] || cut -f1 $KD/FILES.tsv | grep -q '^rebuild/src/' || ! cut -f1 $KD/FILES.tsv | grep -q '^rebuild/include/' ; } && [ -z "$rows" ] && { echo "REFUSED: no rows parsed from $K's FILES.tsv and it is no header-only kit"; exit 1; }
for f in $S/p7_inflight/*.txt; do hit=$(for r in $rows; do grep -qix "$r" $f && echo $r; done); [ -n "$hit" ] && { echo "REFUSED: $K rows in A's in-flight $(basename $f): $hit"; exit 1; }; done
for r in $rows; do grep -qix "$r" $S/hp_samples/active.txt || echo $r >> $S/hp_samples/active.txt; done
rm -rf "$S/codex_review/kits/${K:?}"; cp -r $KD $S/codex_review/kits/$K
[ "$2" = check ] && { echo "CHECKS_OK $K rows: $(echo $rows)"; exit 0; }
bash $S/lfc/ship.sh $K rebuild/candidates/manual/pending/2026-12-23_c c "land: queue $K (account C kit), $(head -1 $KD/README.md | sed 's/^# *//' | cut -c1-150)" $2
