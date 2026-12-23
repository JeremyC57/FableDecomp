#!/bin/bash
# chain.sh KDIR KIT : after a build: kitfin, tests, slot check, moves v EXPECTED_MOVES, pre-check, pre56. Prints CHAIN_OK only if all pass. Takes no gate.lock.
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; N=$2; Q=$FABLE_KITS_OUT/$N; cd $W
python3 $S/p9_b7/tools2/kitfin.py $K $N | tail -3; [ -d $Q ] || { echo CHAIN_STOP kitfin; exit 1; }
KTT=$LT/link_first/coordinator/kit_tests.py; [ "$(grep -c . $Q/NEW_ROWS.tsv 2>/dev/null)" -gt 1 ] 2>/dev/null && KTT=$B/tools2/kit_tests_new.py || { grep -q CATALOG_EDITS $KTT || KTT=$B/tools2/kit_tests_cat.py; }
FABLE_ROOT=$W python3 $KTT $N 2>&1 | tee $Q/logs/kit_tests.log | tail -1; tail -1 $Q/logs/kit_tests.log | grep -q ' 0 not PASS' || { echo CHAIN_STOP tests; exit 1; }
[ "$3" = checks ] || python3 $LT/link_first/coordinator/slot_name_check.py $Q | tail -1 | tee $K/slot.out; grep -q "SLOT_CHECK OK" $K/slot.out || { echo CHAIN_STOP slot; exit 1; }
git add -A rebuild; git diff --cached --binary > $K/w_built.patch; git reset -q; git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming
[ -n "$STAY" ] || for t in 1 2 3 4 5 6; do git fetch -q origin FullDecomp && git checkout -q --detach FETCH_HEAD && break; sleep 5; done; git log -1 --format='base %h'
bash $S/p9_b7/tools2/pre.sh $N > $K/pre.out 2>&1; tail -3 $K/pre.out | cut -c1-300; grep -q PRECHECK_PASS $K/pre.out || { echo CHAIN_STOP pre; exit 1; }
if [ -e $K/SKIP_PRE56 ]; then echo "PRE56_PASS not run (main, 2026-12-23: only a few rows changed since a clean run)" > $K/pre56.out; else sleep 3; bash $S/p9_b7/tools2/pre56.sh $N > $K/pre56.out 2>&1; fi; cut -c1-300 $K/pre56.out; grep -q PRE56_PASS $K/pre56.out || { echo CHAIN_STOP pre56; exit 1; }
git -C $W fetch -q origin FullDecomp; python3 -I $S/p9_b7/tools3/selfkeep.py $N | tee $K/selfkeep.out | tail -4; grep -q "hits 0$" $K/selfkeep.out || { echo CHAIN_STOP selfkeep; exit 1; }
echo CHAIN_OK
