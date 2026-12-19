#!/bin/bash
# symdiffc.sh (CX1c): symdiff.sh against proot_c and the tip commit (safe while a build runs in $W)
# symdiff.sh KITSRC.cpp ADDR : symbol diff (undefined / defined externals) of the HEAD row object vs the kit source object, both built by try.sh
source $S/p9_cx1/env.sh; export S; cd $S/p9_cx1
a=$2; BASE=${BASE:-d0eeeb824c}; mkdir -p w/headc; p=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp | head -1); git -C $W show $BASE:$p > w/headc/$a.cpp
bash tools/tryc.sh w/headc/$a.cpp $a "" x >/dev/null; cp $FABLE_P5_WORK/tryc/$a/$a.obj w/headc/$a.obj
bash tools/tryc.sh $1 $a "" x | tail -1; python3 tools/undefs.py w/headc/$a.obj $FABLE_P5_WORK/tryc/$a/$a.obj | cut -c1-220
