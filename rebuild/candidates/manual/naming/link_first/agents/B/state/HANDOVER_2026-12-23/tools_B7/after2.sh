#!/bin/bash
# after2.sh KDIR KIT : recheck.sh (kit data changed only), then queues gate.sh once if CHAIN_OK
source LANEROOT/p9_b7/env2; K=$1; N=$2
bash $S/p9_b7/tools2/recheck.sh $K $N > $K/chain.out 2>&1; tail -3 $K/chain.out | cut -c1-300
grep -q '^CHAIN_OK' $K/chain.out || { echo AFTER_STOP; exit 1; }
pgrep -f "gate.sh $N" >/dev/null || (setsid nohup flock $S/gate.lock bash $S/p9_b7/tools/gate.sh $N > $S/p9_b7/gate/run_$N.out 2>&1 < /dev/null &); echo AFTER_QUEUED
