#!/bin/bash
# pre8.sh KDIR : every check before a build, on the trial objects: header policy, strongpre, outdiff, selpick, usedchg, calltargets, rowdata, kinds
cd LANEROOT/p9_b4; source ../p9_b4.env; export S LT FABLE_EXE=/opt/fable_retail/Fable.exe; K=$1
bash tools/lmpre.sh $K | grep "STOP\|LOCAL_MODELS" | cut -c1-200
python3 tools/hdrpre.py $K; python3 ../sr/strongpre.py w2 $K/n $K/h $K/wo $K/HAND.tsv 2>&1 | tail -4 | cut -c1-250; echo "strongpre exit ${PIPESTATUS[0]}"
python3 ../sr/outdiff.py w2 $K/n $K/h $K/wo $K/HAND.tsv > $K/outdiff.log 2>&1; cut -c1-300 $K/outdiff.log | tail -6
python3 ../sr/selpick.py w2 $K/n $K/h $K/wo > $K/selpick.log 2>&1; grep "STOP\|LOOK" $K/selpick.log | cut -c1-250
python3 ../sr/usedchg.py "$PWD/k10/f/{}/out" "$PWD/k10/g/{}_h/out" $(cat $K/rows.txt) | tail -3; python3 tools/usedbytes.py $(cat $K/rows.txt) | cut -c1-240
(cd w2; python3 -I $LT/coordinator/kit/calltargets.py ../$K/ct ../$K/n --root . --exe $FABLE_EXE 2>&1 | grep "BAD\|CALLTARGETS" | cut -c1-260; python3 -I $LT/coordinator/kit/rowdata.py ../$K ../$K/n --exe $FABLE_EXE | tail -3 | cut -c1-200)
python3 tools/kinds.py $K
