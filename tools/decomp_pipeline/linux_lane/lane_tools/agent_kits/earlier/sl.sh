#!/bin/bash
# sl.sh <run>: strict-leaf-only grade (no strict headers) of runwork/<run>_work/new/payload.json -> grade_new_sl.txt
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50; K=$A/runwork/$1_work; cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $K/lvw_new_sl
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$K/lvw_new_sl timeout 900 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py $K/new/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_new_sl.txt 2>&1
echo "EXIT $?" >> $K/grade_new_sl.txt
