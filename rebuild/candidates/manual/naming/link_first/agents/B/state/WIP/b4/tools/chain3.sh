source /opt/fable_lane/p9_b4.env; B=$S/p9_b4/tools/build.sh; K=$S/p9_b4/k10
bash $B $S/p9_b4/k_cam B_CAMERATAG_1 $K/rows13.txt > $S/p9_b4/k_cam/run.log 2>&1
bash $B $S/p9_b4/k_s13 B_STRONG_13 $K/rowsS13.txt > $S/p9_b4/k_s13/run.log 2>&1
echo CHAIN_DONE >> $S/p9_b4/k_s13/run.log
