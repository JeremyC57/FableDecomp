#!/bin/bash
# rgrade.sh <run> [strict_headers 0|1]: new_payload.json (newpay.py) graded vland --recheck-landed, strict leaf, overlay = <run>/HEADERS or empty;
# objects in $A/lvw_<run>; cl watchdog 150 s. -> <run>/logs/vland_new.log
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; SH=${2:-0}; n=$(basename $R); mkdir -p $R/logs
python3 $A/tools/newpay.py $R > /dev/null
ov=$A/emptyovl; [ -d $R/HEADERS ] && ov=$R/HEADERS
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_$n; cd $W
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$ov LANDVERIFY_STRICT_HEADERS=$SH LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$n \
  timeout 1800 python3 -u $T/vland.py $R/new_payload.json $A/work/$n/head/oracle.tsv --recheck-landed > $R/logs/vland_new.log 2>&1 &
VP=$!
while kill -0 $VP 2>/dev/null; do
  for p in $(pgrep -f "lvw_$n/" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $R/logs/watchdog.log; kill $p; fi; done
  sleep 5
done
wait $VP; grep -E '^[0-9a-f]{8} ' $R/logs/vland_new.log | cut -c1-200
