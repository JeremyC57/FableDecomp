#!/bin/bash
# inc.sh KIT : tests of landed include rows outside the kit, on the shared worktree at the newest FullDecomp
exec 9>/opt/fable_lane/p9_b4/wtree.lock; flock 9
source /opt/fable_lane/p9_b4.env; export S W FABLE_ROOT=$W; cd $W; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD || exit 3
nice -n 10 python3 /opt/fable_lane/p9_b6/tools/inctests.py $1 > $S/codex_review/kits/$1/logs/inc_tests.log 2>&1; cat $S/codex_review/kits/$1/logs/inc_tests.log | cut -c1-200
