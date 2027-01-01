#!/bin/bash
# try.sh TAG [+SW|-SW ..] : join, compile, compare each row's function with Fable.exe and list differing copies
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh
J=$L/trade/j/$1; mkdir -p $J; rm -f $J/u.obj $J/u.cpp; shift; [ -n "$SRC" ] && cp $SRC $J/u.cpp || python3 $L/trade/join.py $J/u.cpp "$@" > $J/join.txt
env FABLE_ROOT=$W FABLE_REPO=$W nice -n 10 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $J/u.cpp $J/u.obj $FL 2>&1 | grep -v "^u.cpp$" | sed 's/^.*u.cpp(/(/' | cut -c1-230 | head -${N:-20}
rm -f $J/none; [ -f $J/u.obj ] && PYTHONPATH=$KEEP python3 $L/trade/cmp.py $J/u.obj
