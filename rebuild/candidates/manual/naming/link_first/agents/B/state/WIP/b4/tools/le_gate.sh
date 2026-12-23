# le_gate.sh PID : after process PID, the gate of B_LOGICERROR_1 (its pre-gate checks passed; only HDR_AS_HEAD.txt and the README changed since)
source /opt/fable_lane/p9_b4.env; while [ -d /proc/$1 ]; do sleep 5; done; bash $S/p9_b4/tools/gate.sh B_LOGICERROR_1 > $S/p9_b4/k_le/gate2.out 2>&1
