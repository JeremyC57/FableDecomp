#!/bin/bash
# cc.sh SRC OBJ flags... : one compile, own wine prefix, one at a time; paths made absolute first (the lane env changes the folder); at most 100 s
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
SRC=$(realpath "$1") || exit 3; [ -f "$SRC" ] || { echo "no source $1"; exit 3; }; OBJ=$(realpath -m "$2"); shift 2
source $S/wine/env.sh >/dev/null 2>&1; unset LINK
export FABLE_ROOT=$S/wt_gen W=$S/wt_gen WINEPREFIX=$S/wine/prefix2 PYTHONDONTWRITEBYTECODE=1 LANDVERIFY_WORK=$S/research/RS3/work/lv C32X_CC_TIMEOUT=100; mkdir -p $LANDVERIFY_WORK
echo "$(date +%T) $SRC" >> $S/research/RS3/work/cc.log
exec 9>$S/research/RS3/work/cc.lock; flock 9
nice -n 10 python3 $S/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py "$SRC" "$OBJ" "$@"
