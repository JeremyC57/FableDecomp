#!/bin/bash
# after.sh KDIR KIT : waits for rb.sh, then chain.sh, then (CHAIN_OK, no placeholder left in the README) queues gate.sh once
source LANEROOT/p9_b7/env2; K=$1; N=$2
while pgrep -f "rb.sh $K $N" >/dev/null; do sleep 5; done
tail -2 $K/rb.out | cut -c1-300
bash $S/p9_b7/tools2/chain.sh $K $N > $K/chain.out 2>&1; tail -3 $K/chain.out | cut -c1-300
grep -q '^CHAIN_OK' $K/chain.out || { echo AFTER_STOP; exit 1; }
# after.sh queues no gate any more: finish.sh -> orphgate.sh (step 3d first) does it
echo AFTER_CHAIN_OK; exit 0
grep -n '__[A-Z]*__' $FABLE_KITS_OUT/$N/README.md | grep -v "__GATED__\|__destroy\|__uninit" && { echo AFTER_STOP readme; exit 1; }
(cd $W && git show origin/FullDecomp:$LT/coordinator/kit/local_models.py > /dev/null 2>&1 || { echo AFTER_STOP no local_models.py; exit 1; }; [ -f $LT/coordinator/kit/local_models.py ] || { echo AFTER_STOP tree lacks local_models.py; exit 1; }; python3 $LT/coordinator/kit/local_models.py $FABLE_KITS_OUT/$N) || { echo AFTER_STOP local_models; exit 1; }
if [ -n "$STAY" ]; then (setsid nohup flock $S/gate.lock bash $S/p9_b7/tools/gate_stay.sh $N "$STAY" > $S/p9_b7/gate/run_$N.out 2>&1 < /dev/null &); echo AFTER_QUEUED stay; exit 0; fi
pgrep -f "gate.sh $N" >/dev/null || (setsid nohup flock $S/gate.lock bash $S/p9_b7/tools/gate.sh $N > $S/p9_b7/gate/run_$N.out 2>&1 < /dev/null &); echo AFTER_QUEUED
