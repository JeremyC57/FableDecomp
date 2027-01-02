#!/bin/bash
# cc.sh SRC OBJ [flags] : one source with the pinned compiler, as the gate compiles it
cd $W; FABLE_ROOT=${W%/} FABLE_REPO=${W%/} nice -n 10 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py "$@" 2>&1 | grep -i "error\|timeout" | cut -c1-250 | head -6
