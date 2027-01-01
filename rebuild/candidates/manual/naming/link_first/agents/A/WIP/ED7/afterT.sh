#!/bin/bash
# afterT.sh KIT : after a clean build: 3d proof, strict (kit edits standing), 6b with kit texts, 7b per unit, then finish.sh
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; K=$1; KD=$KITS/$K
cp $L/kit_$K/extra/*.tsv $KD/; mkdir -p $KD/logs
bash $KEEP/orph3d.sh $K > $L/o3_$K.log 2>&1; grep -E 'rc|booked' $L/o3_$K.log; grep -q 'orphan_check rc 0' $L/o3_$K.log || { echo "3D NOT CLEAN"; exit 1; }; cp $L/o3_$K/run.log $KD/logs/orphan3d.log
bash $KEEP/restore.sh > /dev/null; bash $KEEP/scan6b.sh $K; grep -q ', 0 clashes' $KD/logs/newself_scan.log || { echo "6B NOT CLEAN"; exit 1; }
bash $KEEP/ownlink_unit.sh $K > $L/olu_$K.log 2>&1; tail -1 $L/olu_$K.log | cut -c1-300; grep -q 'gained 0' $L/olu_$K.log || { echo "7B NOT CLEAN"; exit 1; }; cp $L/olu_$K.log $KD/logs/ownlink_unit.log
cp -r $KD/stage/. $W/; bash $KEEP/ce.sh $K; echo "AFTER PART 1 OK"; bash $KEEP/finish.sh $K; bash $KEEP/scan6b.sh $K | tail -2; echo "AFTER $K END"
