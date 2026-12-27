#!/bin/bash
# review_c.sh KIT : everything A reads before it queues a kit of C
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_coord || exit 1; k=$1; K=rebuild/candidates/manual/naming/link_first/agents/C/kits/$k
(timeout 80 bash $S/lfc/ship_c.sh $k dry > $S/pd/$k.log 2>&1; echo rc $? >> $S/pd/$k.log); grep -E "^rc|STOP|REFUSED|NEW LOCAL|RULE3|NOPDB|UNUSED|NOTE" $S/pd/$k.log | cut -c1-250 | head -25
grep -E "new-self check|pk_all EQ|vtgate2:|GATES_PASS|header equiv|harmless copies" $K/logs/land_check.log | cut -c1-300
for f in HOME_CHANGE PK_DEBT VT_ACCEPT DESCRIPTIVE DIFFCOPY_REF CATALOG_EDITS; do [ $(wc -l < $K/$f.tsv 2>/dev/null || echo 0) -gt 1 ] && { echo "-- $f"; cut -c1-230 $K/$f.tsv | head -25; }; done
[ -f $K/logs/HAND.tsv ] && { python3 $S/lfc/pdb_sig_check.py $K/logs/HAND.tsv | tail -9 | cut -c1-200; cut -f1-4 $K/logs/HAND.tsv | cut -c1-230 | head -45; }
echo; cut -c1-700 $K/README.md | head -${2:-90}
python3 $S/lfc/testclaim.py $K | cut -c1-250
