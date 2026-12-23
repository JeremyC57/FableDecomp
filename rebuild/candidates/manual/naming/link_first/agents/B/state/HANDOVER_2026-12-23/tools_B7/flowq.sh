#!/bin/bash
# flowq.sh PATTERN FLOWOUT QUEUE : when the flow whose command line holds PATTERN has ended with FLOW_DONE (in FLOWOUT), runs flow.sh on the lines of QUEUE
# ("KDIR KIT [args]"), one after the other; reads QUEUE again before each kit, so lines can be added or moved. Stops at the first stop.
B=LANEROOT/p9_b7; P="$1"; F="$2"; Q="$3"; sleep 2; while pgrep -f "flow.sh $P" >/dev/null; do sleep 5; done; grep -q FLOW_DONE $F || { echo "FLOWQ_STOP: $P did not finish"; exit 1; }
while L=$(grep -m1 -v '^#\|^$' $Q) && [ -n "$L" ]; do sed -i "0,\|^$L\$|{\|^$L\$|d}" $Q; bash $B/tools2/flow.sh "$L" || { echo "FLOWQ_STOP at $L"; exit 1; }; done; echo FLOWQ_DONE
