#!/bin/bash
# after.sh KDIR KIT : waits for rb.sh, then chain.sh, then (CHAIN_OK, no placeholder left in the README) queues gate.sh once
source LANEROOT/p9_b7/env2; K=$1; N=$2
while pgrep -f "rb.sh $K $N" >/dev/null; do sleep 5; done
tail -2 $K/rb.out | cut -c1-300
bash $S/p9_b7/tools2/chain6.sh $K $N > $K/chain.out 2>&1; tail -3 $K/chain.out | cut -c1-300
grep -q '^CHAIN_OK' $K/chain.out || { echo AFTER_STOP; exit 1; }
grep -n '__[A-Z]*__' $FABLE_KITS_OUT/$N/README.md | grep -v "__GATED__\|__destroy\|__uninit" && { echo AFTER_STOP readme; exit 1; }
pgrep -f "gate.sh $N" >/dev/null || (setsid nohup flock $S/gate.lock bash $S/p9_b7/tools/gate.sh $N > $S/p9_b7/gate/run_$N.out 2>&1 < /dev/null &); echo AFTER_QUEUED
