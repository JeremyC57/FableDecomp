#!/bin/bash
# g1.sh <run> "<addr...>" <tag>: grade only those rows of the run (ONLY), overlay <run>/HEADERS (or HOVL), strict headers SH (default 1)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); tag=$3; while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
ONLY="$2" python3 $A/tools/newpay.py $R >/dev/null; cp $R/new_payload.json $A/work/$n/p_$tag.json; rm -rf $A/lvw_$tag; cd $W
H=${HOVL:-$R/HEADERS}; [ -d $H ] || H=$A/emptyovl
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$H LANDVERIFY_STRICT_HEADERS=${SH:-1} LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$tag timeout 1800 python3 -u $T/vland.py $A/work/$n/p_$tag.json $A/work/$n/head/oracle.tsv --recheck-landed > $A/work/$n/vland_$tag.log 2>&1
grep -E "^[0-9a-f]{8} +[A-Z_]+(\(|  )" $A/work/$n/vland_$tag.log | grep -v WARN | awk '{print $1,$2,$3}'
