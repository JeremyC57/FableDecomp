#!/bin/bash
# chain.sh [HEAD]: B_CTIMER_1: merge FullDecomp into wt2, build with the stock builder, tracker, kitfin, tests, step 5 and 6b pre-checks; stops at the first problem
source /opt/fable_lane/p9_b6/env2; cd $S/p9_b6 || exit 1; K=$S/p9_b6/k55; KN=B_CTIMER_1; KIT=$FABLE_KITS_OUT/$KN; N=$(ls k55/thin/*.cpp | wc -l)
bash tools/throw.sh || exit 1
for f in k55/thin/*.cpp; do a=$(basename $f .cpp); git -C $W diff --name-only 414ce9ef5e HEAD -- rebuild/src rebuild/tests | grep -- "$a" && { echo "STOP a landing changed $a since the trial"; exit 1; }; done
export FABLE_RB_SAMENAME="00daab70 00e57bb0 00e9c360 00d08790 00d51520 00d56790 00d83fa0 00d9f6c0 00da30b0 00daabd0 00db5330 00de6c20 00deb280 00df2f90 00e02e50 00e0f8a0 00e10e60 00e11670 00e5d0b0 00e5d110 00e7c8e0 00e96110 00e9fb40 00e9fba0"
echo "base $(git -C $W log -1 --format=%h) $(date) rows $N"
(cd $W; m=$(python3 $S/p9_b6/tools/censmiss.py $K); echo "census first: $m"; [ -z "$m" ] || echo $m >> $K/cens_rows.txt; [ -z "$m" ] || bash $S/p9_b6/tools/cens.sh $m > $K/cens.log 2>&1)
python3 k55/apply.py || { echo STOP apply; exit 1; }
bash tools/rb6.sh $K $KN --pk-debt $K/pkd.tsv > k55/rb.out 2>&1; cut -c1-300 k55/rb.out
grep -q "build: $N rows proven.* 0 lines left" k55/rb.out || { echo STOP build; exit 1; }
python3 tools/trkcheck.py $K > k55/trkcheck.out 2>&1; tc=$?; cat k55/trkcheck.out; [ $tc = 0 ] || { echo STOP tracker; exit 1; }
python3 tools/fillreadme.py $K $K/out
python3 tools/kitfin.py k55 $KN || { echo STOP kitfin; exit 1; }
python3 tools/catpre.py $KIT || { echo "STOP catalog or oracle old values"; exit 1; }
python3 tools/leafpre.py k55 $KIT || { echo "STOP leaf line (gate 4)"; exit 1; }
python3 tools/objpre.py k55 $KIT || { echo "STOP step 7c before the gate"; exit 1; }
(cd $W && python3 -I $LT/coordinator/kit/local_models.py $KIT origin/FullDecomp) || { echo "STOP local models"; exit 1; }
(cd $W && python3 $LT/link_first/coordinator/kit_tests.py $KN > $K/kit_tests.log 2>&1); cp $K/kit_tests.log $KIT/logs/; tail -1 $K/kit_tests.log
tail -1 $K/kit_tests.log | grep -q "$N rows, 0 not PASS" || { echo STOP tests; exit 1; }
bash tools/ownpre.sh $K $KN || { echo "STOP ownpre (gate 7c)"; exit 1; }
(cd $W && python3 $S/p9_b6/tools/inctests.py $KN > $K/inctests.log 2>&1); tail -1 $K/inctests.log; tail -1 $K/inctests.log | grep -q "INC_TESTS.* 0 not PASS" || { echo "STOP tests of include rows"; exit 1; }
bash tools/debtobj.sh $K; bash tools/step5.sh $S/p9_b6/env2 $K $KN > $K/step5.out 2>&1; cut -c1-250 $K/step5.out; tail -1 $K/step5.out | grep -q ' 0 stopping' || { echo "STOP step5"; exit 1; }
bash tools/ctpre.sh $K $KN || { echo "STOP call targets (gate 4c)"; exit 1; }
bash tools/vtacc.sh $S/p9_b6/env2 $K $KN || { echo "STOP vtgate2"; exit 1; }
bash tools/pre6b_l.sh $S/p9_b6/env2 $K $KN; tail -1 $K/pre6b/result.txt | grep -q 'rc=0' || { echo "STOP pre6b $(date)"; exit 1; }
ns=$(grep -o '[0-9]* define the self: [0-9]* identical' $K/pre6b/result.txt | grep -o '[0-9]*' | tr '\n' ' '); set -- $ns; [ "$1" = "$2" ] || [ -f $KIT/DIFFCOPY_OK.txt ] || { echo "STOP 6b: $1 definers, $2 identical, no DIFFCOPY_OK.txt"; exit 1; }
echo "CHAIN_OK $(date)"
