#!/bin/bash
# nogate.sh <census_out> <census_list> <out> <sym>...: rerun the CLANGFAIL rows of a census without the clang gate
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32
c=$1; l=$2; o=$3; shift 3
for t in $(grep CLANGFAIL $c | cut -f1); do f=$(grep "/$t.cpp$" $l | head -1); NOGATE=1 bash $A/gen/scan1.sh $f $t "$@"; done > $o 2>&1
echo NOGATE_DONE >> $o
