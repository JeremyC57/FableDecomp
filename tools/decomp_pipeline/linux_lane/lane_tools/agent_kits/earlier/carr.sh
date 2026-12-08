#!/bin/bash
# carr.sh <addr> <src> <outdir> [flags]: cl1 compile + pk_all summary (NEQ lines)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; unset TMPDIR TMP
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50; a=$1; src=$2; o=$3; shift 3
HOV=${HOV:-$A/HEADERS} CLT=280 bash $A/gen/cl1.sh $src $o "$@" > $o.cl.log 2>&1; tail -1 $o.cl.log
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
cd $W; timeout 600 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $o/row.obj $a --tsv > $o.pk.tsv 2>&1
echo "$a $(awk -F'\t' '!/^#/{print $1}' $o.pk.tsv | sort | uniq -c | tr '\n' ' ')"
grep -P "^NEQ" $o.pk.tsv | awk -F'\t' '{print "  ",$1,$3,$6,$7,$8,substr($10,1,150)}'
