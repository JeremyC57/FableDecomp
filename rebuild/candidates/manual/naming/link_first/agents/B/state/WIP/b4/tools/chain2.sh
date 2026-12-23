source /opt/fable_lane/p9_b4.env; K=$S/p9_b4/k10; until grep -q CHAIN_DONE $S/p9_b4/k_cat/run.log; do sleep 5; done
cd $S/p9_b4/w2; git checkout -q -- rebuild; python3 $S/p9_b4/tools/mkkit.py $S/p9_b4/k_s10 $K/rows10.txt $S/p9_b4/k_s10/homes.txt B4S10 > $S/p9_b4/k_s10/mk.log 2>&1
bash $S/p9_b4/tools/build.sh $S/p9_b4/k_s10 B_STRONG_10 $K/rows10.txt > $S/p9_b4/k_s10/run.log 2>&1
