#!/bin/bash
# ship_b.sh KIT [dry]: ship one account-B kit from agents/B/kits through A's queue (stub-gate check, A in-flight check, active.txt update, ship.sh).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$1; W=$S/wt_coord
B=$W/rebuild/candidates/manual/naming/link_first/agents/B; KD=$B/kits/$K
cd $W; git fetch -q origin FullDecomp; git merge-base --is-ancestor HEAD FETCH_HEAD && git checkout -q --detach FETCH_HEAD
[ -d "$KD" ] || { echo "no B kit $KD"; exit 1; }
G=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
[ -e $KD/WITHDRAWN.md ] && { echo "REFUSED: $K is withdrawn by B (WITHDRAWN.md)"; exit 1; }
cmp -s $KD/land_check.sh $G/land_check.stub.sh || cmp -s $KD/land_check.sh $G/land_check.sh || { echo "REFUSED: $K land_check.sh is not A's stub"; exit 1; }
grep -q "_GATES_PASS" $KD/logs/land_check.log 2>/dev/null || { echo "REFUSED: no GATES_PASS in $K's log"; exit 1; }
rows=$(cut -f1 $KD/FILES.tsv | grep -oiE '_[0-9a-f]{8}\.cpp$' | tr 'A-F' 'a-f' | sed 's/^_//; s/\.cpp$//' | sort -u); [ -n "$rows" ] || { echo "REFUSED: no rows parsed from $K's FILES.tsv"; exit 1; }
for f in $(ls $S/p7_inflight/*.txt | grep -v /B_STRONG.txt); do b=$(basename $f);   # B_STRONG.txt is B's own claim list
  hit=$(for r in $rows; do grep -qi "$r" $f && echo $r; done); [ -n "$hit" ] && { echo "REFUSED: $K rows in A's in-flight $b: $hit"; exit 1; }; done
for r in $rows; do grep -qix "$r" $S/hp_samples/active.txt || echo $r >> $S/hp_samples/active.txt; done
rm -rf $S/codex_review/kits/$K; cp -r $KD $S/codex_review/kits/$K
[ "$2" = check ] && { echo "CHECKS_OK $K rows: $(echo $rows)"; exit 0; }
bash $S/lfc/ship.sh $K rebuild/candidates/manual/pending/2026-12-20_b b "land: queue $K (account B kit), $(head -1 $KD/README.md | sed 's/^# *//' | cut -c1-150)" $2
