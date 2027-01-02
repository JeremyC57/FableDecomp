#!/bin/bash
# finish.sh KIT : everything between a finished build and the README, in order (the tree still edited). Kit files written by hand must stand in $L/kit_KIT/extra/ (copied over; EXPECTED_MOVES.tsv there replaces the builder's).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED7.env; cd $W; K=$1; KD=$KITS/$K; T=tools/decomp_pipeline/linux_lane/lane_tools
echo "== strict"; bash $KEEP/strict.sh $K 2>&1 | tail -1
bash $KEEP/restore.sh; cp $L/kit_$K/extra/*.tsv $L/kit_$K/extra/*.txt $KD/ 2>/dev/null; ls $L/kit_$K/extra
echo "== tests"; bash $KEEP/nr.sh $K; nice -n 10 python3 $T/link_first/coordinator/kit_tests.py $K > $KD/logs/kit_tests.log 2>&1; tail -1 $KD/logs/kit_tests.log; bash $KEEP/restore.sh
echo "== owner link (7b)"; bash $KEEP/ownlink.sh $K 2>&1 | tail -12
echo "== handover"; bash $KEEP/handover.sh $K > $L/ho.txt 2>&1; grep -E "^rc|clashes|define the self|CALLTARGETS|SLOT_CHECK|class tables:|class tables with|BIG|ASM" $L/ho.txt | cut -c1-260
grep -q . $KD/ROWS.txt && { echo "== link of the new rows (7)"; bash $KEEP/rowlink.sh $K; }; echo "== pk"; bash $KEEP/pkgate.sh $K > $L/pk.txt 2>&1; grep STOP $L/pk.txt | cut -c1-150 | head -20; tail -1 $L/pk.txt
bash $KEEP/vthead.sh $K 2>&1 | tail -1; python3 $KEEP/orph.py $K 2>&1 | tail -3 | cut -c1-200
echo "== pre-check"; LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $KD $L/out_$K > $KD/logs/precheck.log 2>&1; tail -2 $KD/logs/precheck.log | cut -c1-300; bash $KEEP/restore.sh; echo "FINISH $K END"
