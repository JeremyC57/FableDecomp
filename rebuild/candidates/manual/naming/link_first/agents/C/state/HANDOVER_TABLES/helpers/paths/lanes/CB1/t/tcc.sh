#!/bin/bash
# tcc.sh TREE ROW...: compile a behaviour test of TREE by hand and print the errors
X=$1; shift; source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $X; export W=$X FABLE_ROOT=$X FABLE_REPO=$X
for a in "$@"; do f=$(ls rebuild/tests/*/*/*_${a}_test.cpp); echo "== $a"; timeout 60 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $L/v12/tcc.obj -I$X/rebuild/include /Od /W3 2>&1 | grep -E "error|rc=" | cut -c1-330 | head -12; done
