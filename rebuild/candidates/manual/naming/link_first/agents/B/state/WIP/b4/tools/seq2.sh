source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; until grep -q SEQ_DONE $S/p9_b4/k_s10/post.log; do sleep 10; done
bash $T/post.sh $S/p9_b4/k_cat B_CATEGORY_1 $S/p9_b4/k_cat/homes.txt > $S/p9_b4/k_cat/post.log 2>&1
grep -q PRECHECK_PASS $S/p9_b4/k_cat/post.log && bash $T/gate.sh B_CATEGORY_1 > $S/p9_b4/k_cat/gate.out 2>&1; echo SEQ2_DONE >> $S/p9_b4/k_cat/post.log
