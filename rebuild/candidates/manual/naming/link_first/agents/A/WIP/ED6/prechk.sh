#!/bin/bash
# prechk.sh KIT : only the pre-check again (as the last step of finish.sh), after a change of the kit's tables in extra/
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; K=$1; KD=$KITS/$K; T=tools/decomp_pipeline/linux_lane/lane_tools
[ -z "$(git status --porcelain)" ] || { echo "WORKTREE NOT CLEAN"; exit 1; }
cp $L/kit_$K/extra/*.tsv $KD/; LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $KD $L/out_$K > $KD/logs/precheck.log 2>&1; tail -2 $KD/logs/precheck.log | cut -c1-300; bash $KEEP/restore.sh; rm -f "${W:?}/ghidra_out/labels_kits_${K:?}_2026-12-31.tsv"; echo "PRECHK $K END"
