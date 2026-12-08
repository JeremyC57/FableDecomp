#!/bin/bash
# gradeRun.sh <workdir> <sides e.g. "head new"> <modes e.g. "strict nonstrict">: vland --recheck-landed per side/mode; new side gets the overlay
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
WK=$1; cd $W
for side in $2; do for m in $3; do
  while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  X=""; [ $m = strict ] && X="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1"
  O=""; [ $side = new ] && O="FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS}"
  rm -rf $WK/lvw_${side}_$m
  env FABLE_ROOT=$W $X $O LANDVERIFY_WORK=$WK/lvw_${side}_$m timeout 900 python3 -u $T/vland.py $WK/payload_$side.json $WK/oracle.tsv --recheck-landed > $WK/vland_${side}_$m.log 2>&1 &
  VP=$!
  while kill -0 $VP 2>/dev/null; do
    for p in $(pgrep -f "agentBEH66/runs/[a-z0-9_]*/lvw_${side}_$m" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $WK/watchdog.log; kill $p; fi; done
    sleep 5
  done
  wait $VP; echo "$side $m exit $?" >> $WK/grade.done
done; done
echo ALLDONE >> $WK/grade.done
