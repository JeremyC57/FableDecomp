#!/bin/bash
# flow2.sh PATTERN "KDIR KIT [args]" .. : flow.sh once the flow whose command line holds PATTERN has ended with FLOW_DONE (file FLOWOUT); stops when it stopped
B=LANEROOT/p9_b7; P="$1"; F="$2"; shift 2; sleep 2; while pgrep -f "flow.sh $P" >/dev/null; do sleep 5; done; grep -q FLOW_DONE $F || { echo "FLOW2_STOP: $P did not finish"; exit 1; }; exec bash $B/tools2/flow.sh "$@"
