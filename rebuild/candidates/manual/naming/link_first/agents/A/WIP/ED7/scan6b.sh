#!/bin/bash
# scan6b.sh KIT : the 6b scan (handover.sh) with the kit's texts in the worktree, for logs/newself_scan.log (from keep/ED6/scan6b.sh)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; K=$1; KD=$KITS/$K
[ -z "$(git status --porcelain)" ] || { echo "WORKTREE NOT CLEAN"; git status --porcelain | head -3; exit 1; }
[ -d "$KD/_work/obj" ] || { echo "NO _work/obj"; exit 1; }
cp -r "$KD/stage/." "$W/"; bash $KEEP/ce.sh $K; echo "stage files in the tree: $(git status --porcelain | wc -l)"
bash $KEEP/handover.sh $K > $L/ho.txt 2>&1; bash $KEEP/restore.sh; tail -3 $KD/logs/newself_scan.log | cut -c1-300; git status --porcelain | head -3; echo "SCAN6B $K END"
