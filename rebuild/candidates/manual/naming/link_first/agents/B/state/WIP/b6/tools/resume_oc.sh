#!/bin/bash
# resume_oc.sh PID : continue my paused orphan_check when B_STRONG_30's gate is past step 3d (or has ended) and no other orphan_check runs
P=$1; G=/opt/fable_lane/p9_b7/gate/B_STRONG_30.log
while :; do
  tr '\0' ' ' < /proc/$P/cmdline 2>/dev/null | grep -q 'p9_b6/k20/out' || { echo "gone $(date)"; exit; }
  past=0; grep '^\[step' $G | tail -1 | grep -q 'step 3d\]\|step [0-2]' || past=1; grep -q 'CHAIN_STOP\|GATES_PASS' $G && past=1
  n=$(pgrep -f 'orphan_check.py' | while read q; do [ "$q" = $P ] && continue; [ "$(ps -o ppid= -p $q | tr -d ' ')" = $P ] && continue; ps -o args= -p $q | grep -q '^python3 .*orphan_check.py' && echo $q; done | wc -l)
  [ $past = 1 ] && [ $n = 0 ] && { kill -CONT $P; echo "resumed $(date)"; exit; }
  sleep 5
done
