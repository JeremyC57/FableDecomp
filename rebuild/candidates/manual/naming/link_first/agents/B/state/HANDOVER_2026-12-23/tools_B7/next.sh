#!/bin/bash
# next.sh KDIR KIT [args] : start.sh as soon as wt2 is free (no build, no orph.sh, no chain on wt2). Gives up after 2 hours.
B=LANEROOT/p9_b7; K=$1; for i in $(seq 1 720); do
 if ! pgrep -f "tools2/full.sh|orph.sh|tools2/after.sh|tools2/chain.sh|tools2/orphgate.sh" >/dev/null; then sleep 2; r=$(bash $B/tools2/start.sh "$@" 2>&1); echo "$(date +%H:%M) $r"; echo "$r" | grep -q started && exit 0; fi; sleep 10; done; echo NEXT_GAVE_UP
