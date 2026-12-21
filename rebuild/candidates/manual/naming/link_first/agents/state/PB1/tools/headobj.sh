#!/bin/bash
# headobj.sh LIST(addr first col) : HEAD row objects via try.sh -> try/h_<a>/<a>.obj
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1; export TRY_TIMEOUT=300
for a in $(cut -f1 $1); do f=$(ls $S/wt_mc1/rebuild/src/compiled/*/*/*_$a.cpp | head -1); cp $f $D/g4/head/h_$a.cpp; bash $D/tools/try.sh $D/g4/head/h_$a.cpp $a 2>/dev/null | head -1; done
echo HEADOBJ_DONE
