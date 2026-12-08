#!/bin/bash
# headgrade.sh <run>: HEAD payload (head/payload.json) graded with the empty overlay, non-strict, -> $A/lvw_<run>_head (objects for HEAD-vs-new diffs)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_${n}_head; cd $W
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/emptyovl LANDVERIFY_WORK=$A/lvw_${n}_head timeout 1800 python3 -u $T/vland.py $R/head/payload.json $A/work/$n/head/oracle.tsv --recheck-landed > $A/work/$n/vland_head.log 2>&1
grep -E "^[0-9a-f]{8} +[A-Z_]+(\(|  )" $A/work/$n/vland_head.log | awk '{print $1,$2,$3}'
