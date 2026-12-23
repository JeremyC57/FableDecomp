#!/bin/bash
# xc.sh ADDR..: compile rows of the side tree $L/o1 against its own headers, compare with HEAD and the exe
cd $W; for a in "$@"; do f=$(ls $L/o1/rebuild/src/compiled/*/*/*_$a.cpp); fl=$(python3 $L/flags.py $a)
 git show HEAD:${f#$L/o1/} > $L/c/h$a.cpp; [ -s $L/c/h$a.obj ] || FABLE_HDR_OVERLAY=$L/hinc/rebuild/include timeout 200 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $L/c/h$a.cpp $L/c/h$a.obj $fl > $L/c/h$a.log 2>&1
 cp $f $L/c/x$a.cpp; rm -f $L/c/n$a.obj; FABLE_HDR_OVERLAY=$L/o1/rebuild/include timeout 200 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $L/c/x$a.cpp $L/c/n$a.obj $fl > $L/c/n$a.log 2>&1 || { grep -m4 error $L/c/n$a.log; continue; }
 python3 $L/leaf.py $a $L/c/h$a.obj $L/c/n$a.obj; done
