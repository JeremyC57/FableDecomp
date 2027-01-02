#!/bin/bash
# rowlink.sh KIT : gate step 7 (link of the kit's NEW rows with DEFINERS.txt), its own text cut out of land_check.sh, on the objects that handover.sh left in $L/ho_KIT. The kit's texts stand in the worktree for the run. Needed only for a kit with new rows.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; K=$1; NR=$KITS/$K; HO=$L/ho_$K; X=$L/rl_$K
[ -s $NR/ROWS.txt ] || { echo "no new rows"; exit 0; }; [ -z "$(git status --porcelain)" ] || { echo "WORKTREE NOT CLEAN"; exit 1; }; rm -rf "${X:?}"; mkdir -p $X
F=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh; sed -n '/^ccone() {/p;/^ccpre() {/p;/^onetu() {/,/^}$/p;/^sy() {/p;/^gained() {/p' $F > $X/fn.sh; sed -n '/^# 7\. real link/,/^step 7c$/p' $F | sed '$d' > $X/step7.sh; [ $(wc -l < $X/step7.sh) -gt 25 ] && [ $(wc -l < $X/fn.sh) -gt 15 ] || { echo "step 7 not found in land_check.sh"; exit 1; }
cp -r $NR/stage/. $W/; bash $KEEP/ce.sh $K > /dev/null; ln -s $HO/lv $X/lv
( LT=tools/decomp_pipeline/linux_lane/lane_tools; KT=$LT/coordinator/kit; export FABLE_ROOT=$W; L=$X; rows=$(grep . $NR/ROWS.txt | tr '\n' ' '); GATE_JOBS=1; stop() { echo "STOP $*"; exit 1; }; step() { :; }; . $X/fn.sh; . $X/step7.sh ) 2>&1 | tail -5; rc=${PIPESTATUS[0]}
bash $KEEP/restore.sh; echo "rowlink rc $rc"
