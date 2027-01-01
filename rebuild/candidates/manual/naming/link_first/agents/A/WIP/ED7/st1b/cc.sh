#!/bin/bash
# cc.sh FILE [flags] : compile one trial
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; f=$1; shift
FABLE_ROOT=${W%/} FABLE_REPO=${W%/} C32X_TOOLSET= FABLE_HDR_OVERLAY=$OV nice -n 10 python3 -I -B $W/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f ${f%.cpp}.obj "$@" | grep -v "C4[0-9]*:" | tail -6 | cut -c1-260
