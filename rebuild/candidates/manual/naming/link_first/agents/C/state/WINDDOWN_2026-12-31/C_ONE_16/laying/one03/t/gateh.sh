#!/bin/bash
# gateh.sh KIT [sha]: as gatew.sh, in headtree
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; export W=$L/headtree FABLE_ROOT=$L/headtree FABLE_REPO=$L/headtree; cd $W || exit 1
bash $L/v12/one03/t/ready.sh $N || { echo "NOT READY: no sha, no gate"; exit 1; }
grep -nE '(^|[ (:])@@[A-Z]+@@|(^|[^A-Za-z0-9_/])(HOMEX|HOMEQ|TESTX|GRADE|LINKX|OUTSIDE|INCL|LOCALS|MOVES|LEFTX|SELX|TABLES|COPIES)([^A-Za-z0-9_.]|$)' $L/k/$N.README.md && { echo PLACEHOLDER; exit 1; }
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; git log --oneline -1
cp $L/k/$N.README.md $KITS/$N/README.md; cp $L/$N.step56.log $KITS/$N/logs/step5_6b.log; cp $L/s56_$N/CALLTARGETS.txt $KITS/$N/logs/calltargets.log; cp $L/$N.usedcopies.log $KITS/$N/logs/usedcopies.log; cp $L/$N.kt.log $KITS/$N/logs/kit_tests.log
PYTHONPATH=$L/v12/one03/t python3 $L/v12/one03/t/fresh.py $N | tail -3; bash $L/v12/one03/t/stagesha.sh $N; [ "$2" = sha ] && exit
bash $L/v12/one03/t/prefullh.sh $N 2>&1 | tail -5
