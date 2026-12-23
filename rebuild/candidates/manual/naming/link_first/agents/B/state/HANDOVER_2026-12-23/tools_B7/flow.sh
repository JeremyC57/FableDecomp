#!/bin/bash
# flow.sh "KDIR KIT [args]" .. : one kit after the other: build (unless --running), chain, finish.sh, orph + gate. Stops at the first kit that does not reach FINISH_ORPH_STARTED.
# finish.sh runs only when KDIR/README_OK exists (I make it after I read the README against the build's lists).
B=LANEROOT/p9_b7
busy(){ pgrep -f "tools2/full.sh|orph.sh LANEROOT/p9_b7/|tools2/after.sh|tools2/chain.sh|tools2/orphgate.sh" >/dev/null; }
for j in "$@"; do set -- $j; K=$B/$1; N=$2; shift 2
 if [ "$1" != --running ]; then while busy; do sleep 5; done; echo "$(date +%H:%M) $N $(bash $B/tools2/start.sh $K $N "$@" 2>&1 | tail -1)"; sleep 5; fi
 while pgrep -f "tools2/full.sh $K $N" >/dev/null || pgrep -f "tools2/after.sh $K $N" >/dev/null; do sleep 5; done
 grep -q '^CHAIN_OK' $K/chain.out 2>/dev/null && [ $K/chain.out -nt $K/build.log ] || { echo "$(date +%H:%M) FLOW_STOP $N chain"; exit 1; }
 echo "$(date +%H:%M) $N CHAIN_OK"; while [ ! -e $K/README_OK ]; do sleep 5; done
 bash $B/tools2/finish.sh $K $N > $K/finish.out 2>&1; tail -1 $K/finish.out; grep -q FINISH_ORPH_STARTED $K/finish.out || { echo "$(date +%H:%M) FLOW_STOP $N finish"; exit 1; }; sleep 5
done; echo FLOW_DONE
