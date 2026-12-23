#!/bin/bash
[ -n "$1" ] || { echo "KIT missing"; exit 1; }
# fintab.sh KIT : (ED3) the builder's checks of a built kit, its edits still in the tree: strict leaf + call targets, restore, pre-check, kit tests, new-self scan, class tables, gate step 6 as the gate reads it, gate step 5
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED3.env; export WINEPREFIX=$S/wine/prefix2; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k; mkdir -p $K/logs; for f in NOHOME_BOOK.tsv VT_ACCEPT.tsv README.md DIFFCOPY_OK.txt; do [ -f $KEEP/$k/$f ] && cp $KEEP/$k/$f $K/; done
echo "## effect"; python3 $KEEP/effect.py $k -v > $K/logs/effect.log 2>&1; head -2 $K/logs/effect.log | cut -c1-300
echo "## strict"; bash $KEEP/strict.sh $k 2>&1 | grep -vE "WARN" | cut -c1-260; bash $KEEP/restore.sh
echo "## pre-check"; LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $K $L/out_$k > $K/logs/precheck.log 2>&1 </dev/null; grep -E "^moves |STOP|stop" $K/logs/precheck.log | cut -c1-300; tail -1 $K/logs/precheck.log | cut -c1-300; bash $KEEP/restore.sh
echo "## kit tests"; nice -n 10 python3 $T/link_first/coordinator/kit_tests.py $k > $K/logs/kit_tests.log 2>&1; grep -vE " PASS$" $K/logs/kit_tests.log | cut -c1-250 | tail -8
echo "## handover"; { bash $KEEP/handover.sh $k; echo "== gate step 6 as the gate reads it"; bash $KEEP/vthead.sh $k; echo "== pk_all (gate step 5)"; nice -n 10 bash $KEEP/pkgate.sh $k v; } > $K/logs/handover_full.log 2>&1; grep -vE "same_as_HEAD|^   [0-9a-f]{8} \[" $K/logs/handover_full.log | cut -c1-330 | tail -80
echo "## END $(date -u +%H:%M)"
