#!/bin/bash
# after the running S11 post: S10 post, S10 gate, S11 gate (each only when its checks passed)
source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; while pgrep -f 'post.sh .*B_STRONG_11' >/dev/null; do sleep 5; done
bash $T/post.sh $S/p9_b4/k_s10 B_STRONG_10 $S/p9_b4/k_s10/homes.txt > $S/p9_b4/k_s10/post.log 2>&1
for n in 10 11; do grep -q "POST_DONE B_STRONG_$n" $S/p9_b4/k_s$n/post.log && grep -q PRECHECK_PASS $S/p9_b4/k_s$n/post.log && bash $T/gate.sh B_STRONG_$n > $S/p9_b4/k_s$n/gate.out 2>&1; done; echo SEQ_DONE >> $S/p9_b4/k_s10/post.log
