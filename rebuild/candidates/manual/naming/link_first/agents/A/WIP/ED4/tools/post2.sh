#!/bin/bash
# post2.sh KIT KEEPFOLDER : the checks of post.sh that finish.sh does not have (class tables against HEAD, retired names, orphans, homes)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; export GATE_JOBS=1 ORPHAN_JOBS=1 FABLE_RUN=1; cd $W; k=$1; K=$KITS/$k; [ -d $K/_work ] || mv $L/work_$k $K/_work
echo "## vthead"; bash $L/tools/vthead.sh $k 2>&1 | tail -4 | cut -c1-250
echo "## retired"; python3 $L/tools/retired.py $k 2>&1 | tail -6 | cut -c1-300
echo "## orphans"; bash $L/tools/orphan_run.sh $k $2 2>&1 | tail -6 | cut -c1-300; bash $L/tools/restore.sh
echo "## homes"; python3 $L/tools/homes.py $k 2>&1 | tail -12 | cut -c1-300; mv $K/_work $L/work_$k; echo "## POST2 $(date -u +%H:%M)"
