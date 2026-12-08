#!/bin/bash
# gh.sh <run> <v: head|new> <m: ns|st|sl>: one vland --recheck-landed grade of runwork/<run>_work/<v>/payload.json
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; K=$A/runwork/$1_work; v=$2; m=$3; cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
case $m in st) X="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1";; sl) X="LANDVERIFY_STRICT_LEAF=1";; *) X="";; esac
rm -rf $K/lvw_${v}_$m
env FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOV:-$A/HEADERS} $X LANDVERIFY_WORK=$K/lvw_${v}_$m timeout 900 python3 -u $T/vland.py $K/$v/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_${v}_$m.txt 2>&1
echo "EXIT $?" >> $K/grade_${v}_$m.txt
