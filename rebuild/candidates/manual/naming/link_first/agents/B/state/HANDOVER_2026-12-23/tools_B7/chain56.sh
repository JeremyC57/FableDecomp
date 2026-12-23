#!/bin/bash
# chain56.sh KDIR KIT : the last two steps of chain.sh (pre56, selfkeep), when only pre56 stopped for a fault of the script; needs pre.out's PRECHECK_PASS
source LANEROOT/p9_b7/env2; K=$1; N=$2; cd $W
grep -q PRECHECK_PASS $K/pre.out || { echo CHAIN_STOP pre; exit 1; }
bash $S/p9_b7/tools2/pre56.sh $N > $K/pre56.out 2>&1; cut -c1-300 $K/pre56.out; grep -q PRE56_PASS $K/pre56.out || { echo CHAIN_STOP pre56; echo AFTER_STOP; exit 1; }
git -C $W fetch -q origin FullDecomp; python3 -I $S/p9_b7/tools3/selfkeep.py $N | tee $K/selfkeep.out | tail -4; grep -q "hits 0$" $K/selfkeep.out || { echo CHAIN_STOP selfkeep; echo AFTER_STOP; exit 1; }
echo CHAIN_OK; echo AFTER_STOP readme
