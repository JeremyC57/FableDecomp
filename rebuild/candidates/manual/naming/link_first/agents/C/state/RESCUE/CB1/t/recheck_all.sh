#!/bin/bash
# recheck_all.sh KIT: after a change of a built kit's lists: allchecks.sh in full on the newest head (pre-check, steps 4 to 6), then chain.sh (pre-check, step 7b, vtown.py, access.py). Ends CHAIN END, B1END in pm/chain_KIT.out
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd $W; rm -f $L/pm/chain_$N.out; git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C
export PYTHONPATH=$L/t; CHKTREE=$W nice bash $L/t/allchecks.sh $N > $L/ac_$N.log 2>&1; bash $L/t/chain.sh $N > $L/pm/chain_$N.out 2>&1; echo B1END >> $L/pm/chain_$N.out
