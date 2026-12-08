#!/bin/bash
# census_g.sh <list> <out> <sym>...: NF532-4 census: scan1.sh (compile + symeq hash) over every source in <list>, -P 4
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export A=$S/w23/agentDEF32
l=$1; o=$2; shift 2; printf '%s\n' "$@" > $o.syms
run1(){ f=$1; t=$(basename $f .cpp); bash $A/gen/scan1.sh $f $t $(cat $2.syms); }
export -f run1
cat $l | xargs -P 4 -I{} bash -c "run1 {} $o" > $o 2>&1
echo CENSUS_DONE >> $o
