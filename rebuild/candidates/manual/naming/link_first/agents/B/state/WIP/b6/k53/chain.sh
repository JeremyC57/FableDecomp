#!/bin/bash
# chain.sh [HEAD]: B_SH_LISTBASE_2: merge FullDecomp into wt2, build with the stock builder, tracker, kitfin, tests, step 5 and 6b pre-checks; stops at the first problem
source /opt/fable_lane/p9_b6/env2; cd $S/p9_b6 || exit 1; K=$S/p9_b6/k53; KN=B_SH_LISTBASE_2; KIT=$FABLE_KITS_OUT/$KN; N=$(ls k53/thin/*.cpp | wc -l)
bash tools/throw.sh || exit 1
for f in k53/thin/*.cpp; do a=$(basename $f .cpp); git -C $W diff --name-only fa48c665c6 HEAD -- rebuild/src rebuild/tests | grep -- "$a" && { echo "STOP a landing changed $a since the trial"; exit 1; }; done
export FABLE_RB_SAMENAME="00558b30 005fbd90 0065b598 006866f0 006fe780 007e7030 008faa80 0090aa40 00936c70 009c6de0 00a175a0 01228e44 01229260"
echo "base $(git -C $W log -1 --format=%h) $(date) rows $N"
(cd $W; m=$(python3 $S/p9_b6/tools/censmiss.py $K); echo "census first: $m"; [ -z "$m" ] || echo $m >> $K/cens_rows.txt; [ -z "$m" ] || bash $S/p9_b6/tools/cens.sh $m > $K/cens.log 2>&1)
python3 k53/apply.py || { echo STOP apply; exit 1; }
bash tools/rb6.sh $K $KN --pk-debt $K/pkd.tsv > k53/rb.out 2>&1; cut -c1-300 k53/rb.out
grep -q "build: $N rows proven.* 0 lines left" k53/rb.out || { echo STOP build; exit 1; }
python3 tools/trkcheck.py $K > k53/trkcheck.out 2>&1; tc=$?; cat k53/trkcheck.out; [ $tc = 0 ] || { echo STOP tracker; exit 1; }
python3 tools/fillreadme.py $K $K/out
python3 tools/kitfin.py k53 $KN || { echo STOP kitfin; exit 1; }
python3 tools/catpre.py $KIT || { echo "STOP catalog or oracle old values"; exit 1; }
python3 tools/leafpre.py k53 $KIT || { echo "STOP leaf line (gate 4)"; exit 1; }
python3 tools/objpre.py k53 $KIT || { echo "STOP step 7c before the gate"; exit 1; }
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
