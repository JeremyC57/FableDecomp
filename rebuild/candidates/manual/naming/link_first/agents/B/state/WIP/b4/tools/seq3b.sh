source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/k_s13; until grep -q SEQ2_DONE $S/p9_b4/k_cat/post.log && grep -q "RUN_DONE B_STRONG_13" $D/run.log 2>/dev/null && [ -f $D/READY ]; do sleep 10; done
bash $T/post.sh $D B_STRONG_13 $D/homes.txt > $D/post.log 2>&1; grep -q PRECHECK_PASS $D/post.log && bash $T/gate.sh B_STRONG_13 > $D/gate.out 2>&1; echo SEQ3_DONE >> $D/post.log
