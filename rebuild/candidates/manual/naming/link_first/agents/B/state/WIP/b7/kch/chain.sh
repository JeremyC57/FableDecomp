#!/bin/bash
# chain.sh : kit B_CHARLESS_1 written, its test, pre-check, pre56, selfkeep
source /opt/fable_lane/p9_b7/env2; B=$S/p9_b7; N=B_CHARLESS_1; Q=$FABLE_KITS_OUT/$N; cd $W; python3 $B/kch/build.py || exit 1
bash $B/tools2/pre.sh $N > $B/kch/pre.out 2>&1; tail -2 $B/kch/pre.out | cut -c1-300; grep -q PRECHECK_PASS $B/kch/pre.out || { echo CHAIN_STOP pre; exit 1; }
sleep 2; bash $B/tools2/pre56.sh $N > $B/kch/pre56.out 2>&1; cut -c1-400 $B/kch/pre56.out; grep -q PRE56_PASS $B/kch/pre56.out || { echo CHAIN_STOP pre56; exit 1; }
python3 -I $B/tools3/selfkeep.py $N | tail -2
echo CHAIN_OK
