#!/bin/bash
# late.sh KIT KEEPFOLDER "subject" : on a new base, without a rebuild: strict, pre-check, kit tests (as finish.sh), then post.sh
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; export GATE_JOBS=1 ORPHAN_JOBS=1; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; k=$1; K=$KITS/$k
[ "$4" = nostrict ] || { echo "## strict"; bash $L/tools/tabs.sh $k; bash $L/tools/strict.sh $k 2>&1 | grep -vE "WARN" | cut -c1-260; bash $L/tools/restore.sh; }
echo "## pre-check"; LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $K $L/out_$k > $K/logs/precheck.log 2>&1 </dev/null; grep -E "^moves |STOP|stop" $K/logs/precheck.log | cut -c1-300; tail -1 $K/logs/precheck.log | cut -c1-300; bash $L/tools/restore.sh
tail -1 $K/logs/precheck.log | grep -q "_PRECHECK_PASS$" || { echo "## END pre-check did not pass"; exit 1; }
[ -d $K/_work ] || mv $L/work_$k $K/_work
echo "## kit tests"; nice -n 10 python3 $T/link_first/coordinator/kit_tests.py $k > $K/logs/kit_tests.log 2>&1; grep -vE " PASS$" $K/logs/kit_tests.log | cut -c1-250 | tail -8
rm -f $W/ghidra_out/labels_kits_${k}_$(date +%F).tsv
bash $L/tools/post.sh "$1" "$2" "$3"
