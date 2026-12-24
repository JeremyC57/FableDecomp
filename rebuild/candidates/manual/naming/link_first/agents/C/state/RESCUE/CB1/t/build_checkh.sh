#!/bin/bash
# build_checkh.sh KIT [build options]: as build_check.sh, in headtree on origin/FullDecomp-C
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; shift; H=$L/headtree; cd $H || exit 1; export W=$H FABLE_ROOT=$H FABLE_REPO=$H GIT_OPTIONAL_LOCKS=0
c() { git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; }
c; git checkout -q --detach ${BASE:-origin/FullDecomp-C}; git log --oneline -1; bash $L/t/mk2.sh $N "$@" > $L/mk_$N.log 2>&1; tail -4 $L/mk_$N.log | cut -c1-300; grep -q "^build exit 0" $L/mk_$N.log || { echo BUILD_FAILED; exit 1; }
c; [ -n "$BASE" ] && [ -n "$DROP" ] && git checkout -q --detach $DROP; export PYTHONPATH=$L/t; python3 $L/t/finish.py $N 2>&1 | tail -2 | cut -c1-200
[ -d $L/k/$N/kitfiles ] && cp $L/k/$N/kitfiles/* $KITS/$N/; [ -d $L/k/$N/kitlogs ] && cp $L/k/$N/kitlogs/* $KITS/$N/logs/
cp $L/k/$N.README.md $KITS/$N/README.md; bash $L/t/stagesha.sh $N; CHKTREE=$H nice bash $L/t/allchecks.sh $N > $L/ac_$N.log 2>&1; tail -5 $L/ac_$N.log | cut -c1-200; echo CHECKED
