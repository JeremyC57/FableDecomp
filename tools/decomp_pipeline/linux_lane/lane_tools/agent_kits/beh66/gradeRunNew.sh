#!/bin/bash
# gradeRunNew.sh <run>: new_payload.json (newpay.py) graded vland --recheck-landed, strict leaf, non-strict headers -> $A/work/<run>/vland_new.log
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
python3 $A/tools/newpay.py $R >/dev/null; rm -rf $A/lvw_$n; cd ${FR:-$W}
FABLE_ROOT=${FR:-$W} FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS} LANDVERIFY_STRICT_HEADERS=${SH:-1} LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$n timeout 1800 python3 -u $T/vland.py $R/new_payload.json $A/work/$n/head/oracle.tsv --recheck-landed > $A/work/$n/vland_new.log 2>&1
grep -E "^[0-9a-f]{8} +[A-Z_]+(\(|  )" $A/work/$n/vland_new.log | grep -v WARN | awk '{print $1,$2,$3}'
