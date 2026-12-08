#!/bin/bash
# grade_nofl.sh <run>: strict grade of the run's new payload with every row's extra flags removed (the catalog flags land_scripted would use)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; K=$A/runwork/$1_work; cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
mkdir -p $K/nofl; python3 -c "
import json;d=json.load(open('$K/new/payload.json'))
for e in d['result']['authored']: e.pop('flags',None)
json.dump(d,open('$K/nofl/payload.json','w'))"
rm -rf "${K:?}/lvw_nofl"
env FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$K/lvw_nofl timeout 900 python3 -u $T/vland.py $K/nofl/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_nofl_st.txt 2>&1
echo "EXIT $?" >> $K/grade_nofl_st.txt
