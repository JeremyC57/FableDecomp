# after seq2: post + gate of CAM, then S13 (each only when the build left nothing)
source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; until grep -q SEQ2_DONE $S/p9_b4/k_cat/post.log; do sleep 10; done
for p in "k_cam B_CAMERATAG_1" "k_s13 B_STRONG_13"; do set -- $p; D=$S/p9_b4/$1; until grep -q "RUN_DONE $2" $D/run.log 2>/dev/null && [ -f $D/READY ]; do sleep 10; done
 bash $T/post.sh $D $2 $D/homes.txt > $D/post.log 2>&1; grep -q PRECHECK_PASS $D/post.log && bash $T/gate.sh $2 > $D/gate.out 2>&1; echo SEQ3_DONE >> $D/post.log; done
