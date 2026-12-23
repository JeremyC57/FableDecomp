#!/bin/bash
# gateonly.sh KDIR KIT : the gate alone (pre-check, 7b and 3d passed before; gate.sh merges the newest FullDecomp first)
cd LANEROOT/p9_b4; unset B4_W B4_LOCK; exec 9>LANEROOT/p9_b4/wtree.lock; flock 9
source LANEROOT/p9_b4.env; D=$S/p9_b4/$1; [ ! -f $D/HOLD ] || { echo "FIN_STOP HOLD"; exit 1; }
grep -q ORPH_PASS $D/orph.log || { echo "FIN_STOP 3d"; exit 1; }
bash tools/gate.sh $2 > $D/gate.out 2>&1; tail -4 $D/gate.out | cut -c1-300; echo FIN_DONE $2
