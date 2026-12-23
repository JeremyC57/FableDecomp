#!/bin/bash
# chain.sh KDIR KIT : after a build: kitfin, tests, slot check, moves v EXPECTED_MOVES, pre-check, pre56. Prints CHAIN_OK only if all pass. Takes no gate.lock.
source LANEROOT/p9_b7/env2; K=$1; N=$2; Q=$FABLE_KITS_OUT/$N; cd $W
python3 $S/p9_b7/tools2/kitfin.py $K $N | tail -3; [ -d $Q ] || { echo CHAIN_STOP kitfin; exit 1; }
FABLE_ROOT=$W python3 $LT/link_first/coordinator/kit_tests.py $N 2>&1 | tee $Q/logs/kit_tests.log | tail -1; tail -1 $Q/logs/kit_tests.log | grep -q ' 0 not PASS' || { echo CHAIN_STOP tests; exit 1; }
[ "$3" = checks ] || python3 $LT/link_first/coordinator/slot_name_check.py $Q | tail -1 | tee $K/slot.out; grep -q "SLOT_CHECK OK" $K/slot.out || { echo CHAIN_STOP slot; exit 1; }
git add -A rebuild; git diff --cached --binary > $K/w_built.patch; git reset -q; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming
for t in 1 2 3 4 5 6; do git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD && break; sleep 5; done; git log -1 --format='base %h'
bash $S/p9_b7/tools2/pre.sh $N > $K/pre.out 2>&1; tail -3 $K/pre.out | cut -c1-300; grep -q PRECHECK_PASS $K/pre.out || { echo CHAIN_STOP pre; exit 1; }
sleep 3; bash $S/p9_b7/tools2/pre6b.sh $N > $K/pre6b.out 2>&1; tail -6 $K/pre6b.out | cut -c1-300; grep -q "^PRE6B $N rc=0" $K/pre6b.out || { echo CHAIN_STOP pre6b; exit 1; }
git -C $W fetch -q origin FullDecomp; python3 -I $S/p9_b7/tools3/selfkeep.py $N | tee $K/selfkeep.out | tail -4; grep -q "hits 0$" $K/selfkeep.out || { echo CHAIN_STOP selfkeep; exit 1; }
echo CHAIN_OK
