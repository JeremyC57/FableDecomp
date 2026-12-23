source /opt/fable_lane/p9_b4.env; until grep -q 'POST_STOP\|POST_DONE' $S/p9_b4/k_s10/post.log; do sleep 5; done
bash $S/p9_b4/tools/build.sh $S/p9_b4/k_s13 B_STRONG_13 $S/p9_b4/k10/rowsS13.txt > $S/p9_b4/k_s13/run.tmp 2>&1; mv $S/p9_b4/k_s13/run.tmp $S/p9_b4/k_s13/run.log
