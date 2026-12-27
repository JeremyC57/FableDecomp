#!/bin/bash
# finish.sh KIT "subject" : (NE4) all builder checks of a built kit, in the gate's order, with the kit's edits still in the tree: strict leaf, restore, pre-check, restore, kit tests, handover.sh, scratch paths, ship.sh dry
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; export GATE_JOBS=1 ORPHAN_JOBS=1; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k
echo "## strict"; bash $L/tools/tabs.sh $k; bash $L/tools/strict.sh $k 2>&1 | grep -vE "WARN" | cut -c1-260; bash $L/tools/restore.sh
echo "## pre-check"; LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $K $L/out_$k > $K/logs/precheck.log 2>&1 </dev/null; grep -E "^moves |STOP|stop" $K/logs/precheck.log | cut -c1-300; tail -1 $K/logs/precheck.log | cut -c1-300; bash $L/tools/restore.sh
tail -1 $K/logs/precheck.log | grep -q "_PRECHECK_PASS$" || { echo "## END pre-check did not pass"; exit 1; }
echo "## kit tests"; nice -n 10 python3 $T/link_first/coordinator/kit_tests.py $k > $K/logs/kit_tests.log 2>&1; grep -vE " PASS$" $K/logs/kit_tests.log | cut -c1-250 | tail -8
echo "## handover"; { bash $L/tools/handover.sh $k; echo "== pk_all (gate step 5)"; nice -n 10 bash $L/tools/pkgate.sh $k; } 2>&1 | grep -vE "same_as_HEAD|^   [0-9a-f]{8} \[" | cut -c1-330
grep -h "^CLASH" $L/ho_$k/STRONGDEF.txt | cut -c1-200 | sed 's/^/## CLASH STOP /'
sed -i "s#$S#\$S#g; s#/tmp/claude-0/s/849410746575/scratchpad#\$S#g" $K/logs/* $K/README.md
echo "## ship dry"; rm -rf $L/work_$k; mv $K/_work $L/work_$k; bash $S/lfc/ship.sh $k rebuild/candidates/manual/pending/2026-12-26_e4 e4 "$2" dry 2>&1 | cut -c1-300; echo "ship rc ${PIPESTATUS[0]}"; echo "## END $(date -u +%H:%M)"
