#!/bin/bash
# census_all.sh: recheck payload (catalog flags) for every landed row that mentions CUIState, graded --recheck-landed into lvw_census
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; K=$A/runwork/census; mkdir -p $K
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
cd $W && python3 $T/recheck.py $K $(cat $A/x/cuistate_rows.txt) > $K/recheck.log 2>&1
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
FABLE_ROOT=$W LANDVERIFY_WORK=$A/lvw_census timeout 5000 python3 -u $T/vland.py $K/payload.json $K/oracle.tsv --recheck-landed > $K/vland.log 2>&1
echo CENSUS_DONE $(find $A/lvw_census -name '*.obj' ! -name '*.t.obj' | wc -l)
