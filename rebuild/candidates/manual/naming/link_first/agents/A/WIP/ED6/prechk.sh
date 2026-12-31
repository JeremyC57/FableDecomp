#!/bin/bash
# prechk.sh KIT : only finish.sh's last step (the pre-check) again, on the packed kit
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; K=$1; KD=$KITS/$K; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
bash $KEEP/restore.sh; [ -z "$(git status --porcelain)" ] || { echo "tree not clean"; exit 1; }
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $KD $L/out_$K > $KD/logs/precheck.log 2>&1; tail -2 $KD/logs/precheck.log | cut -c1-300; bash $KEEP/restore.sh; git status --porcelain | head; echo PRECHK END
