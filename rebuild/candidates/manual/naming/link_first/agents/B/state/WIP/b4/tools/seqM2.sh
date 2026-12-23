source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/k_s13; until grep -q SEQ_DONE $S/p9_b4/k_s10/post.log && grep -q "RUN_DONE B_STRONG_13" $D/run.log 2>/dev/null && [ -f $D/BUILD_OK ]; do sleep 10; done
bash $T/post.sh $D B_STRONG_13 $D/homes.txt > $D/post.log 2>&1; until [ -f $D/CLAIMED ]; do sleep 10; done
grep -q PRECHECK_PASS $D/post.log && bash $T/gate.sh B_STRONG_13 > $D/gate.out 2>&1; echo SEQM_DONE >> $D/post.log
