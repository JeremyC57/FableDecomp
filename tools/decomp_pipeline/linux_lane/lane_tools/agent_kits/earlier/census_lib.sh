#!/bin/bash
# census_lib.sh <name> <addr...>: recheck payload (catalog flags) for the given landed rows, graded --recheck-landed into lvw_c_<name>
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; n=$1; shift; K=$A/runwork/c_$n; mkdir -p $K
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
cd $W && python3 $T/recheck.py $K "$@" > $K/recheck.log 2>&1
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_c_$n; FABLE_ROOT=$W LANDVERIFY_WORK=$A/lvw_c_$n timeout 3000 python3 -u $T/vland.py $K/payload.json $K/oracle.tsv --recheck-landed > $K/vland.log 2>&1
echo CENSUS_DONE $(find $A/lvw_c_$n -name '*.obj' ! -name '*.t.obj' | wc -l)
