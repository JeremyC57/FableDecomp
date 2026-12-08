#!/bin/bash
# lcall.sh <run>...: land_check pre (stops at the claim stage: the coordinator adds the DEF18 claim line), then lcrest (the rest), per run
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PATH=$S/w23/agentDEF56/shim:$PATH; A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; L=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/land_check.py; cd $W
for r in "$@"; do
  while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  rm -rf $A/lc/$r $A/lc/${r}_rest; mkdir -p $A/lc
  timeout 1800 python3 $L pre $A/runs/$r --claim DEF56 --work $A/lc/$r > $A/runs/$r/evidence/land_check_pre.txt 2>&1
  while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
  REL=${REL:-} timeout 1800 python3 $A/gen/lcrest.py $A/runs/$r $A/lc/${r}_rest > $A/runs/$r/evidence/land_check_rest.txt 2>&1
  rm -rf $A/lc/${r}_rest/headwd
done
echo LC_DONE
