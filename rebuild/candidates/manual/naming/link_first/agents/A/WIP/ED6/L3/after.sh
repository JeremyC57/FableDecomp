#!/bin/bash
# after.sh [moves for expmoves.py] : the steps after the build of C_ONE_LEFT3. On the flag commit: moves, table lines, 3d proof, 6b, 7b, strict; then the worktree goes to the real head (L1/base.txt) for the rest (finish2.sh: tests, pre-check).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/keep/ED6/e.sh; K=C_ONE_LEFT3; KD=$S/codex_review/kits/$K; L=$S/lanes/ED2; Q=$S/keep/ED6; T=$S/wt_ed2
grep -q '^build: .* 0 lines left' $L/build_$K.log || { echo "BUILD NOT CLEAN"; exit 1; }
cd $T; python3 $Q/expmoves.py $K "$@" | cut -c1-300 || exit 1
cp $L/kit_$K/extra/*.tsv $KD/; cp $L/kit_$K/extra/DIFFCOPY_OK.txt $KD/; [ -f $Q/L3/tab.py ] && { python3 $Q/L3/tab.py || exit 1; }; mkdir -p $KD/logs
python3 $S/keep/ED6/L3/resid.py && bash $S/keep/ED6/L1/tc.sh w/v8 > /dev/null 2>&1; (cd $S/lanes/ED2/n1; python3 $S/keep/ED6/L3/resid.py write | tail -1)
bash $Q/orph3d.sh $K > $L/o3.log 2>&1; grep -E 'rc|booked' $L/o3.log | cut -c1-200; grep -q 'orphan_check rc 0' $L/o3.log || { echo "3D NOT CLEAN"; exit 1; }
W=$T bash $S/keep/ED2/restore.sh > /dev/null; bash $Q/scan6b.sh $K; grep -q ', 0 clashes' $KD/logs/newself_scan.log || { echo "6B NOT CLEAN"; grep CLASH $L/ho_$K/STRONGDEF.txt | cut -c1-200; exit 1; }
bash $Q/ownlink_unit.sh $K > $L/olu.log 2>&1; tail -1 $L/olu.log; grep -q 'gained 0' $L/olu.log || { echo "7B NOT CLEAN"; exit 1; }
cp -r $KD/stage/. $T/; bash $S/keep/ED2/strict.sh $K > $L/strict_$K.log 2>&1; tail -1 $L/strict_$K.log; W=$T bash $S/keep/ED2/restore.sh > /dev/null
b=$(sed 's/.*DROP=//' $Q/L3/base.txt); git -C $T checkout -q --detach $b; echo "head $(git -C $T log --oneline -1 | cut -c1-60)"
bash $L/nc/finish2.sh $K > $L/fin_$K.log 2>&1; tail -2 $KD/logs/precheck.log | cut -c1-300; rm -f $T/ghidra_out/labels_kits_${K}_2026-12-31.tsv $T/ghidra_out/labels_kits_${K}_2027-01-01.tsv
tail -1 $L/pk.txt | grep -q "PKGATE $K PASS" || { echo "PKGATE NOT PASS"; cat $(ls -td $L/pkw.*/ | head -1)l/pk/gained_*.tsv | cut -c1-200; exit 1; }; tail -1 $L/pk.txt; bash $Q/scan6b.sh $K; echo "AFTER END"
