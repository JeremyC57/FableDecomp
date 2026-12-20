#!/bin/bash
# clerr.sh SRC [N] : compile SRC in p9_lf17/proot, print errors (timeout CLERR_TIMEOUT, default 120 s)
R=$(realpath $1)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_lf10_3.env; export FABLE_ROOT=$S/p9_lf17/proot; mkdir -p $(dirname $R)/w; cd $FABLE_ROOT && timeout ${CLERR_TIMEOUT:-120} nice python3 -B $S/p9_lf3/tools/clerr.py $R | grep -E "error|warning C4" | head -${2:-8}; echo "rc=${PIPESTATUS[0]}"
