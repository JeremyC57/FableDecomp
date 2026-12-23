#!/bin/bash
# chain.sh [HEAD]: B_LHNET_2: merge FullDecomp into wt2, build with the stock builder, tracker, kitfin, tests, step 5 and 6b pre-checks; stops at the first problem
source LANEROOT/p9_b6/env2; cd $S/p9_b6 || exit 1; K=$S/p9_b6/k67; KN=B_LHNET_2; KIT=$FABLE_KITS_OUT/$KN; N=$(ls k67/thin/*.cpp | wc -l)
git -C $S/wt_b6 fetch -q origin; git -C $S/wt_b6 log -600 --format=%s origin/FullDecomp | grep -q "LF kit C_CAFILE_1)" || { echo "STOP C_CAFILE_1 has not landed (main: build after it, or leave the unit 00560d00 out)"; exit 1; }
bash tools/throw.sh || exit 1
for f in k67/thin/*.cpp; do a=$(basename $f .cpp); git -C $W diff --name-only 1161994612 HEAD -- rebuild/src rebuild/tests | grep -- "$a" && { echo "STOP a landing changed $a since the trial"; exit 1; }; done
echo "base $(git -C $W log -1 --format=%h) $(date) rows $N"
(cd $W; m=$(python3 $S/p9_b6/tools/censmiss.py $K); echo "census first: $m"; [ -z "$m" ] || echo $m >> $K/cens_rows.txt; [ -z "$m" ] || bash $S/p9_b6/tools/cens.sh $m > $K/cens.log 2>&1)
python3 k67/hdr.py $W || { echo STOP header; exit 1; }
bash tools/newhdr.sh $K || { echo STOP new header; exit 1; }
python3 k67/apply.py || { echo STOP apply; exit 1; }
(source env3; python3 tools/handgap.py k67 k67/l/n) || { echo "STOP HAND lines missing (handgap)"; exit 1; }
(source env3; python3 tools/neqpre.py k67 $S/p9_b6/k67/l | cut -c1-250; exit ${PIPESTATUS[0]}) || { echo "STOP step 5 copies (neqpre)"; exit 1; }
python3 tools/secondtarget.py k67 | cut -c1-250; [ ${PIPESTATUS[0]} = 0 ] || { echo "STOP a kit name is bound elsewhere (secondtarget)"; exit 1; }
(source env3; python3 tools/labelpre.py k67) || { echo "STOP a proof line is gone (labelpre)"; exit 1; }
(source env3; python3 tools/clash6b.py k67/l/n k67/l/h w2/c6/k67 k67/HAND.tsv > k67/clash6b.out) || { grep -v ^HEAD k67/clash6b.out | cut -c1-250; echo "STOP strong definitions (clash6b)"; exit 1; }
(source env3; python3 tools/selfdup.py k67 | cut -c1-200; exit ${PIPESTATUS[0]}) || { echo "STOP an outside row defines a kit name (selfdup)"; exit 1; }
bash tools/rb7.sh $K $KN --pk-debt $K/pkd.tsv > k67/rb.out 2>&1; cut -c1-300 k67/rb.out
grep -q "build: $N rows proven.* 0 lines left" k67/rb.out || { echo STOP build; exit 1; }
bash tools/rdstep.sh $K || { echo "STOP row data (gate 4d)"; exit 1; }
python3 tools/trkcheck.py $K > k67/trkcheck.out 2>&1; tc=$?; cat k67/trkcheck.out; [ $tc = 0 ] || { echo STOP tracker; exit 1; }
python3 tools/fillreadme.py $K $K/out
python3 tools/kitfin.py k67 $KN || { echo STOP kitfin; exit 1; }
python3 tools/catpre.py $KIT || { echo "STOP catalog or oracle old values"; exit 1; }
python3 tools/leafpre.py k67 $KIT || { echo "STOP leaf line (gate 4)"; exit 1; }
python3 tools/objpre.py k67 $KIT || { echo "STOP step 7c before the gate"; exit 1; }
(cd $W && python3 -I $LT/coordinator/kit/local_models.py $KIT origin/FullDecomp) || { echo "STOP local models"; exit 1; }
python3 tools/hdrlist.py $K $KIT || { echo "STOP rows with a local class missing in HDR_AS_HEAD.txt (gate 4)"; exit 1; }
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
