#!/bin/bash
# census.sh <name> <addrfile>: compile the HEAD sources of the listed landed rows (recheck.py payload, vland --recheck-landed, non-strict,
# in chunks of 36 under timeout 900) and keep the objects in $A/census/<name>/lvw_<k>, for relocation-symbol scans.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
N=$1; F=$2; D=$A/census/$N; mkdir -p $D; cd $W
split -l 36 -d $F $D/chunk_
for c in $D/chunk_*; do
  k=$(basename $c); while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  mkdir -p $D/rc_$k; python3 $T/recheck.py $D/rc_$k $(cat $c) > $D/rc_$k.log 2>&1
  FABLE_ROOT=$W LANDVERIFY_WORK=$D/lvw_$k timeout 900 python3 -u $T/vland.py $D/rc_$k/payload.json $D/rc_$k/oracle.tsv --recheck-landed > $D/vland_$k.log 2>&1 &
  VP=$!
  while kill -0 $VP 2>/dev/null; do
    for p in $(pgrep -f "$D/lvw_$k" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $D/watchdog.log; kill $p; fi; done
    sleep 5
  done
  wait $VP
done
echo CENSUS_DONE > $D/DONE
