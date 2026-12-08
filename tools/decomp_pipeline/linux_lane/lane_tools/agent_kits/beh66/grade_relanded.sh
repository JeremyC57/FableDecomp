#!/bin/bash
# grade_relanded.sh <unitdir> <tag>: strict vland --recheck-landed on payload_relanded.json / oracle_relanded.tsv, with the cl watchdog
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
U=$1; tag=$2
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_$tag; cd $W
FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS} LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$tag \
  timeout 1800 python3 -u $T/vland.py $U/payload_relanded.json $U/oracle_relanded.tsv --recheck-landed > $U/vland_relanded.log 2>&1 &
VP=$!
while kill -0 $VP 2>/dev/null; do
  for p in $(pgrep -f "lvw_$tag" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" | tee -a $U/watchdog.log; kill $p; fi; done
  sleep 5
done
wait $VP; grep -E '^[0-9a-f]{8} ' $U/vland_relanded.log
