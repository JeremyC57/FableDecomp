source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/k_s12; until grep -q 'POST_' $S/p9_b4/k_s13/post.log 2>/dev/null; do sleep 10; done
bash $T/w2/post.sh $D B_STRONG_12 $D/homes.txt > $D/post.log 2>&1
grep -q PRECHECK_PASS $D/post.log && bash $T/w2/gate.sh B_STRONG_12 > $D/gate.out 2>&1; echo SEQ12_DONE >> $D/post.log
