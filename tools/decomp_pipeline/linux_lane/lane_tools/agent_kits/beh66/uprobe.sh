#!/bin/bash
# uprobe.sh <src> <obj> <leaflist.tsv: addr leaf len>: one cl compile (HOVL overlay), then rc.py each leaf
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
src=$1; obj=$2; L=$3; cd $W
if [ "${NOCOMP:-0}" = 0 ]; then rm -f $obj; bash $A/tools/clc.sh $src $obj || exit 1; fi
while read a leaf len; do printf "%s " $a; python3 $A/tools/rc.py $obj "$leaf" $a $len | head -1; done < $L
