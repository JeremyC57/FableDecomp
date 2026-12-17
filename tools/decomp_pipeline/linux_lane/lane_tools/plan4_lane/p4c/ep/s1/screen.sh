#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c1 W=$S/wt_p4c1; cd $FABLE_ROOT; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
python3 tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4b/ep0/ep0_screen.py $S/p4c/ep/s1/POOL.tsv $S/p4c/ep/s1 && python3 tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4b/ep0/precheck.py $S/p4c/ep/s1/SCREEN.tsv $S/p4c/ep/s1/PRECHECK.tsv
