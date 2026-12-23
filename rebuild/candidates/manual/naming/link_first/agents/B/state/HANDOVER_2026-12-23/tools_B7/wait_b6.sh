#!/bin/bash
# wait_b6.sh : starts kp2 when B6's builder for B_LINKREPAIR_1 holds orphan2.lock (its python runs, not only the flock that waits). Gives up after 6 hours.
for i in $(seq 2160); do
 if ps -eo args | grep -E '^(nice -n [0-9]+ )?python3 .*respell_batch.* build .*--kit-id B_LINKREPAIR_1( |$)' | grep -qv grep; then date; bash LANEROOT/p9_b7/tools2/start.sh LANEROOT/p9_b7/kp2 B_PRIMHANDLE_2; exit; fi
 sleep 10
done; echo GAVE_UP
