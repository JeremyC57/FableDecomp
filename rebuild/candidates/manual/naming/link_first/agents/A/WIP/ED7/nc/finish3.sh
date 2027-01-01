cd $W; bash $KEEP/pkgate.sh C_NCURE_14 > $L/pk.txt 2>&1; tail -3 $L/pk.txt | cut -c1-300
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh $KITS/C_NCURE_14 $L/out_C_NCURE_14 > $KITS/C_NCURE_14/logs/precheck.log 2>&1; tail -2 $KITS/C_NCURE_14/logs/precheck.log | cut -c1-300; bash $KEEP/restore.sh; echo "FINISH3 END"
