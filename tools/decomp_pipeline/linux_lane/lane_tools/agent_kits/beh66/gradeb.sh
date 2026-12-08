#!/bin/bash
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
N=$1; B=$A/batches/$N; cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_$N
FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS} LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$N \
  timeout 1800 python3 -u $T/vland.py $B/payload.json $S/batch/BEH66_${N}_oracle.tsv > $B/vland.log 2>&1 &
VP=$!
while kill -0 $VP 2>/dev/null; do
  for p in $(pgrep -f "agentBEH66/lvw_$N" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $B/watchdog.log; kill $p; fi; done
  sleep 5
done
wait $VP; echo "exit $?" > $B/grade.done
