#!/bin/bash
# scan6b.sh KIT : the 6b scan (handover.sh) with the kit's texts in the worktree, for logs/newself_scan.log; finish.sh runs it on the restored tree, where rows outside the kit that include a kit file still read HEAD's text
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; unset ED6W; . $S/keep/ED6/e.sh; K=$1; KD=$S/codex_review/kits/$K; T=$S/wt_ed2
[ -z "$(git -C $T status --porcelain)" ] || { echo "WORKTREE NOT CLEAN"; exit 1; }
[ -d "$KD/_work/obj" ] || { echo "NO _work/obj"; exit 1; }
cp -r "$KD/stage/." "$T/"; bash $S/keep/ED6/ce.sh $K; echo "stage files in the tree: $(git -C $T status --porcelain | wc -l)"
bash $S/keep/ED2/handover.sh $K > $S/lanes/ED2/ho.txt 2>&1; W=$T bash $S/keep/ED2/restore.sh; tail -3 $KD/logs/newself_scan.log | cut -c1-300; git -C $T status --porcelain | head -3; echo "SCAN6B $K END"
