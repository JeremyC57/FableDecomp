#!/bin/bash
# cmp.sh ADDR...: compile HEAD's text (HEAD's headers) and the present text of a row (catalog flags); leaf.py then compares both with the exe
cd $W; CC="timeout 200 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py"; mkdir -p $L/c
[ -d $L/hinc ] || { mkdir -p $L/hinc; git archive HEAD rebuild/include | tar x -C $L/hinc; }
for a in "$@"; do f=$(cd rebuild/src/compiled; ls */*/*_$a.cpp); fl=$(python3 $L/flags.py $a)
 git show HEAD:rebuild/src/compiled/$f > $L/c/h$a.cpp
 [ -s $L/c/h$a.obj ] || FABLE_HDR_OVERLAY=$L/hinc/rebuild/include $CC $L/c/h$a.cpp $L/c/h$a.obj $fl > $L/c/h$a.log 2>&1 || { echo "$a HEAD compile"; tail -5 $L/c/h$a.log; continue; }
 rm -f $L/c/n$a.obj; $CC rebuild/src/compiled/$f $L/c/n$a.obj $fl > $L/c/n$a.log 2>&1 || { echo "$a NEW compile"; grep -m6 "error\|TIMEOUT" $L/c/n$a.log; continue; }
 python3 $L/leaf.py $a $L/c/h$a.obj $L/c/n$a.obj; done
