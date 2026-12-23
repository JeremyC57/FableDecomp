#!/bin/bash
# seqR2.sh KDIR KIT : the rest of post.sh after step 5 / 6b (their log is clean per stops.py), then the gate
exec 9>/opt/fable_lane/p9_b4/wtree.lock; flock 9   # one chain at a time on the shared worktree
source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/$1; N=$2; KD=$S/codex_review/kits/$N; cd $W; export FABLE_ROOT=$W
python3 $T/stops.py $N $S/p9_b4/pf/sd_$N.log && grep -q '^rc=0' $S/p9_b4/pf/sd_$N.log || exit 1
{ python3 $LT/link_first/coordinator/slot_name_check.py $KD 2>&1 | tail -4; bash $T/pre.sh $N 4; echo POST_DONE $N; } >> $D/post.log 2>&1
grep -q PRECHECK_PASS $D/post.log && bash $T/gate.sh $N > $D/gate.out 2>&1; echo SEQN_DONE >> $D/post.log
