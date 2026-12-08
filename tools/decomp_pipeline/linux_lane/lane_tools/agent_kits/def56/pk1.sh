#!/bin/bash
# pk1.sh <obj> <addr> <leaf>: pk_all summary (non-NOADDR lines) of one object
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
W=$S/w23/wt_DEF56; cd $W
FABLE_ROOT=$W python3 -I -B $W/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py "$1" "$2" --leaf="$3" --tsv | grep -v "^#" | cut -f1,10 | grep -v "^NOADDR" | cut -c1-110
