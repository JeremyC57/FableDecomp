#!/bin/bash
# chain2.sh KDIR KIT : chain.sh from the slot check on, in the gate tree (TREE) while wt2 builds another kit. Needs logs/kit_tests.log with 0 not PASS. Takes no gate.lock; not beside a gate.
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$(readlink -f $1); N=$2; Q=$FABLE_KITS_OUT/$N; export TREE=LANEROOT/wt_b7 W=LANEROOT/wt_b7 FABLE_ROOT=LANEROOT/wt_b7; cd $W
[ -z "$(git status --porcelain -- rebuild ghidra_out docs tools)" ] || { echo CHAIN_STOP tree not clean; exit 1; }
tail -1 $Q/logs/kit_tests.log | grep -q ' 0 not PASS' || { echo CHAIN_STOP tests; exit 1; }
python3 $LT/link_first/coordinator/slot_name_check.py $Q | tail -1 | tee $K/slot.out; grep -q "SLOT_CHECK OK" $K/slot.out || { echo CHAIN_STOP slot; exit 1; }
for t in 1 2 3 4 5 6; do git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD && break; sleep 5; done; git log -1 --format='base %h'
bash $B/tools2/pre.sh $N > $K/pre.out 2>&1; tail -3 $K/pre.out | cut -c1-300; grep -q PRECHECK_PASS $K/pre.out || { echo CHAIN_STOP pre; exit 1; }
sleep 3; bash $B/tools2/pre56.sh $N > $K/pre56.out 2>&1; cut -c1-300 $K/pre56.out; grep -q PRE56_PASS $K/pre56.out || { echo CHAIN_STOP pre56; exit 1; }
python3 -I $B/tools3/selfkeep.py $N | tee $K/selfkeep.out | tail -4; grep -q "hits 0$" $K/selfkeep.out || { echo CHAIN_STOP selfkeep; exit 1; }
echo CHAIN_OK
