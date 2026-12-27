#!/bin/bash
# post.sh KIT KEEPFOLDER "subject" : after finish.sh (or a change of the kit's own tables): handover checks, step 5, class table against HEAD, retired names, orphans, ship dry, homes. Log: caller's redirect
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; export GATE_JOBS=1 ORPHAN_JOBS=1 FABLE_RUN=1; cd $W; exec 9>$L/run_kit.lock; flock -n 9 || { echo "## END locked"; exit 1; }
k=$1; K=$KITS/$k; [ -d $K/_work ] || mv $L/work_$k $K/_work
echo "## handover"; { bash $L/tools/handover.sh $k; echo "== pk_all"; nice -n 10 bash $L/tools/pkgate.sh $k; } 2>&1 | grep -vE "same_as_HEAD|^   [0-9a-f]{8} \[" | cut -c1-330; grep -h "^CLASH" $L/ho_$k/STRONGDEF.txt | cut -c1-200 | sed 's/^/## CLASH STOP /'
echo "## vthead"; bash $L/tools/vthead.sh $k 2>&1 | tail -4 | cut -c1-250
echo "## retired"; python3 $L/tools/retired.py $k 2>&1 | tail -6 | cut -c1-300
echo "## orphans"; bash $L/tools/orphan_run.sh $k $2 2>&1 | tail -6 | cut -c1-300; bash $L/tools/restore.sh
sed -i "s#$S#\$S#g; s#/tmp/claude-0/s/849410746575/scratchpad#\$S#g" $K/logs/* $K/README.md
echo "## ship dry"; rm -rf $L/work_$k; mv $K/_work $L/work_$k; bash $S/lfc/ship.sh $k rebuild/candidates/manual/pending/2026-12-26_e4 e4 "$3" dry 2>&1 | grep -v NOPDB | cut -c1-300; echo "ship rc ${PIPESTATUS[0]}"
echo "## homes"; python3 $L/tools/homes.py $k 2>&1 | tail -12 | cut -c1-300; echo "## END $(date -u +%H:%M)"
