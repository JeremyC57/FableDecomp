source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/k_s13; until grep -q SEQC_DONE $S/p9_b4/k_cat/post.log 2>/dev/null; do sleep 10; done
bash $T/post.sh $D B_STRONG_13 $D/homes.txt > $D/post.log 2>&1
grep -q PRECHECK_PASS $D/post.log && bash $T/gate.sh B_STRONG_13 > $D/gate.out 2>&1; echo SEQM_DONE >> $D/post.log
