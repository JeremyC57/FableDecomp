#!/bin/bash
# b1.sh KIT [options]: clean W on origin, build_check.sh and chain.sh of a kit without new headers or flags; ends B1END
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $W; K=${1:?}; shift
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; unset BASE DROP
rm -f $L/ac_$K.log $L/$K.precheck.log $L/pm/chain_$K.out; bash $L/t/build_check.sh $K "$@" > $L/bc_$K.log 2>&1
bash $L/t/chain.sh $K > $L/pm/chain_$K.out 2>&1; echo B1END >> $L/pm/chain_$K.out
