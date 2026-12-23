#!/bin/bash
# finish.sh KDIR KIT : after AFTER_STOP readme (chain passed, only __OUTSIDE__ open): outside.py, kitfin, selfkeep, local_models, gate queued
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; N=$2; cd $W || exit 1
grep -q '^CHAIN_OK' $K/chain.out || { echo FINISH_STOP chain; exit 1; }
python3 $B/tools2/copiescheck.py $K $N || { echo FINISH_STOP copiescheck; exit 1; }   # main, 2026-12-23: list of differing copies from the merged tree
python3 $B/tools2/outside.py $K $N || { echo FINISH_STOP outside; exit 1; }
cp $FABLE_KITS_OUT/$N/logs/kit_tests.log $K/kit_tests.log || { echo FINISH_STOP kit_tests.log; exit 1; }
python3 $B/tools2/localtsv.py $FABLE_KITS_OUT/$N $K || { echo FINISH_STOP localtsv; exit 1; }
python3 $B/tools2/kitfin.py $K $N | tail -1; cp $K/kit_tests.log $FABLE_KITS_OUT/$N/logs/kit_tests.log; grep -n '__[A-Z]*__' $FABLE_KITS_OUT/$N/README.md | grep -v "__GATED__\|__destroy\|__uninit" && { echo FINISH_STOP readme; exit 1; }
python3 -I $B/tools3/selfkeep.py $N | tail -1; python3 $LT/coordinator/kit/local_models.py $FABLE_KITS_OUT/$N | tee $K/lm.out | grep "REVIEW\|STOP\|BAD\|local_models"; grep -q "STOP" $K/lm.out && { echo FINISH_STOP local_models; exit 1; }
python3 $B/tools2/bareinline.py $FABLE_KITS_OUT/$N || { echo FINISH_STOP bare __forceinline; exit 1; }
pgrep -f "tools2/full" >/dev/null && { echo FINISH_STOP a build runs in wt2; exit 1; }
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming
# main 2026-12-23: step 3d (orphaned spellings) before the gate; the gate is queued only on ORPH_PASS. start.sh waits for it.
pgrep -f "orphgate.sh $N" >/dev/null || (setsid nohup bash $B/tools2/orphgate.sh $N > $B/gate/orph_$N.out 2>&1 < /dev/null &); echo FINISH_ORPH_STARTED
