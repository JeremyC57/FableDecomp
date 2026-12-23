#!/bin/bash
# orphgate.sh KIT : sr/orph.sh on the idle wt2, then the gate (only on ORPH_PASS)
source LANEROOT/p9_b7/env2; B=$S/p9_b7; N=$1
bash $S/sr/orph.sh $B/env2 $N; rc=$?
[ $rc = 0 ] || { echo "ORPHGATE_STOP $N"; exit 1; }
pgrep -f "tools/gate.sh $N\$" >/dev/null || (setsid nohup flock $S/gate.lock bash $B/tools/gate.sh $N > $B/gate/run_$N.out 2>&1 < /dev/null &); echo ORPHGATE_QUEUED
