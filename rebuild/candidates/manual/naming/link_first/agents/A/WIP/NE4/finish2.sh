#!/bin/bash
# finish2.sh KIT KEEPFOLDER "subject" : after an author file changed (EXPECTED_MOVES, README, RESIDUAL_OK): copy them in, pre-check and ship.sh dry again
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k; E=$KEEP/$2
cp $E/EXPECTED_MOVES.tsv $K/; bash $KEEP/restore.sh
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $K $L/out_$k > $K/logs/precheck.log 2>&1 </dev/null; grep -E "^moves |STOP|stop|UNEXPECTED|MISSING" $K/logs/precheck.log | cut -c1-300; tail -1 $K/logs/precheck.log | cut -c1-300; bash $KEEP/restore.sh
sed -i "s#$S#\$S#g; s#/tmp/claude-0/s/849410746575/scratchpad#\$S#g" $K/logs/* $K/README.md
python3 $KEEP/patchcut.py $k; bash $S/lfc/ship.sh $k rebuild/candidates/manual/pending/2026-12-22_ne ne "$3" dry 2>&1 | cut -c1-300; echo "ship rc ${PIPESTATUS[0]}"; echo "## END $(date -u +%H:%M)"
