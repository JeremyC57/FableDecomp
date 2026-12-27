#!/bin/bash
# bis.sh NAME: compile $S/cb1tmp/bis/NAME.cpp with o6's headers, 12 s limit
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/o6; H=$(ls -d $L/v12/kt/head_*); cd $H; T=$S/cb1tmp/bis
for n in "$@"; do echo "== $n"; FABLE_ROOT=$H FABLE_REPO=$H C32X_CC_TIMEOUT=12 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $T/$n.cpp $T/$n.obj -I$D/inc -I$H/rebuild/include 2>&1 | head -12 | cut -c1-260; done
