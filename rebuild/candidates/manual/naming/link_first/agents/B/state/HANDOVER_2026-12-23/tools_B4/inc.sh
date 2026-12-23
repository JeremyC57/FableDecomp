#!/bin/bash
# inc.sh KIT : tests of landed include rows outside the kit, on the shared worktree at the newest FullDecomp
exec 9>${B4_LOCK:-LANEROOT/p9_b4/wtree.lock}; flock 9
source LANEROOT/p9_b4.env; export S W FABLE_ROOT=$W; cd $W; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD || exit 3
KD=$S/codex_review/kits/$1; [ "$(wc -l < $KD/NEW_ROWS.tsv 2>/dev/null || echo 0)" -gt 1 ] && python3 $LT/coordinator/kit/apply_new_rows.py $KD/NEW_ROWS.tsv > /dev/null   # new rows have no catalog entry yet
nice -n 10 python3 LANEROOT/p9_b6/tools/inctests.py $1 > $S/codex_review/kits/$1/logs/inc_tests.log 2>&1; cat $S/codex_review/kits/$1/logs/inc_tests.log | cut -c1-200
git reset -q --hard; git clean -fdq -- rebuild
