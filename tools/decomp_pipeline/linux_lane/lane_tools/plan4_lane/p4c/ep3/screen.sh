#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c3 W=$S/wt_p4c3; cd $FABLE_ROOT; echo "AT=$(git rev-parse --short=10 HEAD)"
python3 $S/p4c/ep/tools/ep0_screen_n.py $S/p4c/ep3/POOL.tsv $S/p4c/ep3 && python3 tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4b/ep0/precheck.py $S/p4c/ep3/SCREEN.tsv $S/p4c/ep3/PRECHECK.tsv
