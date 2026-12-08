#!/bin/bash
# grade_head.sh <run>: vland --recheck-landed of the HEAD payload, ns and strict
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF4; W=$S/w23/wt_DEF4; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; K=$A/runwork/$1_work
cd $W; while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
for m in ns st; do
  rm -rf $K/lvw_head_$m
  if [ $m = st ]; then X="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1"; else X=""; fi
  env FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS $X LANDVERIFY_WORK=$K/lvw_head_$m timeout 2400 python3 -u $T/vland.py $K/head/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_head_$m.txt 2>&1
  echo "EXIT $?" >> $K/grade_head_$m.txt
done
