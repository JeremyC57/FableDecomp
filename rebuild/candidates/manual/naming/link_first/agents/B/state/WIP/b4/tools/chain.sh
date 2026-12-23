source /opt/fable_lane/p9_b4.env; B=$S/p9_b4/tools/build.sh; K=$S/p9_b4/k10
bash $B $S/p9_b4/k_s11 B_STRONG_11 $K/rows11.txt > $S/p9_b4/k_s11/run.log 2>&1
bash $B $S/p9_b4/k_cat B_CATEGORY_1 $K/rows12.txt > $S/p9_b4/k_cat/run.log 2>&1
echo CHAIN_DONE >> $S/p9_b4/k_cat/run.log
