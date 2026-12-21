#!/bin/bash
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1; cd $D/probe
while IFS=$'\t' read a o s; do echo "$a $(TRY_TIMEOUT=150 python3 $D/tools/prune2.py $D/probe/g_$a.cpp $a $D/try/s_$o/$o.obj "$s" 2>&1 | tail -1)" >> prune.log; done < $1
echo PRUNE_DONE >> prune.log
