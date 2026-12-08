#!/bin/bash
# qk.sh <src> <addr> <len> <leaf>: cl1 compile, cmpfull diff count, pk_all NEQ lines (quick loop)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
o=$A/x/qk_$2; bash $A/gen/cl1.sh $1 $o >/dev/null 2>&1 || { echo CL_FAIL; exit 1; }
echo "$2 diff=$(bash $A/gen/cmpfull.sh $o/row.obj "$4" $2 $3 400 | grep -vc int3)"
cd $W; python3 $T/pk_all/pk_all.py $o/row.obj $2 --tsv --merge-anon --fold-eg --leaf="$4" > $o/pk.tsv 2>&1
awk -F'\t' '$1=="NEQ"{print "   NEQ",$3,$6,$7,$8,substr($10,1,110)}' $o/pk.tsv
