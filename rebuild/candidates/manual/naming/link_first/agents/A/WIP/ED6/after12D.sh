#!/bin/bash
# after12D.sh : the steps after the build of C_ONE_12D, the cheap ones that found trouble first: moves, table line, 3d proof, 6b, 7b; stops there if one is not clean; then finish.sh
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/keep/ED6/e.sh; K=C_ONE_12D; KD=$S/codex_review/kits/$K; L=$S/lanes/ED2
grep -q '^build: .* 0 lines left' $L/build_$K.log || { echo "BUILD NOT CLEAN"; exit 1; }
cd $S/wt_ed2; python3 $S/keep/ED6/expmoves.py $K "$@" | cut -c1-200 || exit 1
cp $L/kit_$K/extra/*.tsv $KD/; mkdir -p $KD/logs
bash $S/keep/ED6/orph3d.sh $K > $L/o3.log 2>&1; grep -E 'rc|booked' $L/o3.log | cut -c1-200; grep -q 'orphan_check rc 0' $L/o3.log || { echo "3D NOT CLEAN"; exit 1; }
bash $S/keep/ED2/handover.sh $K > $L/ho.txt 2>&1; tail -3 $KD/logs/newself_scan.log | cut -c1-300; grep -q ', 0 clashes' $KD/logs/newself_scan.log || { echo "6B NOT CLEAN"; grep CLASH $L/ho_$K/STRONGDEF.txt | cut -c1-200; exit 1; }
bash $S/keep/ED6/ownlink_unit.sh $K > $L/olu.log 2>&1; tail -1 $L/olu.log; grep -q 'gained 0' $L/olu.log || { echo "7B NOT CLEAN"; exit 1; }
cp -r $KD/stage/. $S/wt_ed2/   # finish.sh reads the edited tree for its strict step and restores it itself
bash $S/keep/ED2/finish.sh $K > $L/fin_$K.log 2>&1; tail -2 $KD/logs/precheck.log | cut -c1-200; rm -f $S/wt_ed2/ghidra_out/labels_kits_${K}_2026-12-31.tsv $S/wt_ed2/ghidra_out/labels_kits_${K}_2027-01-01.tsv; tail -1 $L/pk.txt | grep -q "PKGATE $K PASS" || { echo "PKGATE NOT PASS"; cat $(ls -td $L/pkw.*/ | head -1)l/pk/gained_*.tsv | cut -c1-200; exit 1; }; tail -1 $L/pk.txt; bash $S/keep/ED6/scan6b.sh $K; echo "AFTER END"
