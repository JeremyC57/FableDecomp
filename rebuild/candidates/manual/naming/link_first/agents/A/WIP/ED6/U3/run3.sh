#!/bin/bash
# run3.sh KIT : build, then 3d, 6b, 7b per unit, strict and the rest (after UI/run.sh)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/keep/ED6/e.sh; K=$1; KD=$S/codex_review/kits/$K; L=$S/lanes/ED2; Q=$S/keep/ED6; T=$S/wt_ed2; export GATE_JOBS=${ED6_JOBS:-$(tail -1 $S/landq.log | grep -q start && echo 1 || echo 2)}
(unset ED6W W; nice -n 10 bash $Q/U3/build3.sh $K) > $L/build_$K.log 2>&1; tail -5 $L/build_$K.log | cut -c1-300
grep -q '^build: .* 0 lines left' $L/build_$K.log || { echo "BUILD NOT CLEAN"; exit 1; }
[ -n "$(ls $L/kit_$K/extra)" ] && cp $L/kit_$K/extra/* $KD/; mkdir -p $KD/logs; cd $T
python3 $Q/expmoves.py $K | cut -c1-300 || exit 1
bash $Q/orph3d.sh $K > $L/o3.log 2>&1; grep -q 'orphan_check rc 0' $L/o3.log || { echo "3D NOT CLEAN"; cat $L/o3.log; exit 1; }; echo 3d ok
W=$T bash $S/keep/ED2/restore.sh > /dev/null; bash $Q/scan6b.sh $K; grep -q ', 0 clashes' $KD/logs/newself_scan.log || { echo "6B NOT CLEAN"; grep CLASH $L/ho_$K/STRONGDEF.txt | cut -c1-200; exit 1; }
bash $Q/ownlink_unit.sh $K > $L/olu.log 2>&1; tail -1 $L/olu.log; grep -q 'gained 0' $L/olu.log || { echo "7B NOT CLEAN"; exit 1; }
cp -r $KD/stage/. $T/; bash $Q/ce.sh $K; bash $S/keep/ED2/strict.sh $K > $L/strict_$K.log 2>&1; tail -1 $L/strict_$K.log; grep -qE 'headers: ([0-9]+) / \1 ' $L/strict_$K.log || { echo "STRICT NOT CLEAN"; grep -v ' PASS ' $L/strict_$K.log | grep -v 'WARN' | head; W=$T bash $S/keep/ED2/restore.sh > /dev/null; exit 1; }; W=$T bash $S/keep/ED2/restore.sh > /dev/null
bash $L/nc/finish2.sh $K > $L/fin_$K.log 2>&1; tail -2 $KD/logs/precheck.log | cut -c1-300; rm -f $T/ghidra_out/labels_kits_${K}_2027-01-01.tsv
tail -1 $L/pk.txt | cut -c1-200; bash $Q/scan6b.sh $K | tail -3; echo "RUN END"
