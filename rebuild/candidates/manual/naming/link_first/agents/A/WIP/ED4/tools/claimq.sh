#!/bin/bash
# claimq.sh ROWSFILE : the claim lines of account B or C that are not released, per row (empty = free or mine)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; cd $W
for a in $(cat $1); do python3 $L/tools/claims3.py $a | grep "COORDINATION_CLAIMS" | grep -vE "\| (released|done|landed) \||\| A \|" | sed "s/^ */$a /" | cut -c1-200; done | sort -u
