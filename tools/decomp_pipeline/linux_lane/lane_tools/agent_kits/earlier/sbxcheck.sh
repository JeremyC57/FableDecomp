#!/bin/bash
# sbxcheck.sh <name> <addr...>: recheck (catalog flags) the rows in the post-land sandbox $A/x/sbx (FABLE_ROOT), --recheck-landed
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; SB=$A/x/sbx; T=$SB/tools/decomp_pipeline/linux_lane/lane_tools; n=$1; shift; K=$A/runwork/s_$n; rm -rf $K; mkdir -p $K
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
cd $SB && FABLE_ROOT=$SB python3 $T/recheck.py $K "$@" > $K/recheck.log 2>&1
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_s_$n; cd $SB && FABLE_ROOT=$SB LANDVERIFY_WORK=$A/lvw_s_$n timeout 3000 python3 -u $T/vland.py $K/payload.json $K/oracle.tsv --recheck-landed > $K/vland.log 2>&1
echo SBX_DONE
