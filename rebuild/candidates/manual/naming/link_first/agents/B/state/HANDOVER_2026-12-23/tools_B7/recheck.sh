#!/bin/bash
# recheck.sh KDIR KIT : kit data changed, sources did not: kitfin (keeping the test log), pre-check, pre56 (tree must be free)
source LANEROOT/p9_b7/env2; K=$1; N=$2; Q=$FABLE_KITS_OUT/$N; cd $W; cp $Q/logs/kit_tests.log $K/kit_tests.log
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming
python3 $S/p9_b7/tools2/kitfin.py $K $N | tail -2; cp $K/kit_tests.log $Q/logs/kit_tests.log
bash $S/p9_b7/tools2/pre.sh $N > $K/pre.out 2>&1; tail -3 $K/pre.out | cut -c1-400; grep -q PRECHECK_PASS $K/pre.out || { echo CHAIN_STOP pre; exit 1; }
sleep 2; bash $S/p9_b7/tools2/pre56.sh $N > $K/pre56.out 2>&1; cut -c1-300 $K/pre56.out; grep -q PRE56_PASS $K/pre56.out || { echo CHAIN_STOP pre56; exit 1; }
echo CHAIN_OK
