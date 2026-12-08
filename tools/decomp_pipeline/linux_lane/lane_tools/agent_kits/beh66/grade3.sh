#!/bin/bash
# grade3.sh <workdir> <newpayload> <headpayload> <oracle>: vland --recheck-landed: new non-strict (objects kept), new strict, HEAD strict; each under timeout 900.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
WK=$1; NP=$2; HP=$3; OR=$4; cd $W
g() { # tag payload strict
  while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  rm -rf $WK/lvw_$1
  if [ "$3" = 1 ]; then export LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1; else unset LANDVERIFY_STRICT_HEADERS LANDVERIFY_STRICT_LEAF; fi
  FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS} LANDVERIFY_WORK=$WK/lvw_$1 timeout 900 python3 -u $T/vland.py $2 $OR --recheck-landed > $WK/vland_$1.log 2>&1 &
  VP=$!
  while kill -0 $VP 2>/dev/null; do
    for p in $(pgrep -f "lvw_$1" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $WK/watchdog.log; kill $p; fi; done
    sleep 5
  done
  wait $VP; echo "$1 exit $?" >> $WK/grade3.done
}
g new_ns $NP 0; g new_st $NP 1; g head_st $HP 1
echo ALLDONE >> $WK/grade3.done
