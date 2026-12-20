#!/bin/bash
# symdiff.sh KITSRC.cpp ADDR : symbol diff (undefined / defined externals) of the HEAD row object vs the kit source object, both built by try.sh
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; export S; cd $S/p9_cx1
a=$2; mkdir -p w/head; p=$(cd $W && ls rebuild/src/compiled/*/*/*_$a.cpp | head -1); git -C $W show HEAD:$p > w/head/$a.cpp
bash tools/try.sh w/head/$a.cpp $a "" x >/dev/null; cp $FABLE_P5_WORK/try/$a/$a.obj w/head/$a.obj
bash tools/try.sh $1 $a "" x | tail -1; python3 tools/undefs.py w/head/$a.obj $FABLE_P5_WORK/try/$a/$a.obj | cut -c1-220
