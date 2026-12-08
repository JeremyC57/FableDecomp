#!/bin/bash
# lcrel.sh <run> <REL tags>: lcrest with the given T3 tags released (re-key / pull simulation), after the stock lcall
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50; cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lc/${1}_rel; REL=$2 timeout 1800 python3 $A/gen/lcrest.py $A/runs/$1 $A/lc/${1}_rel > $A/runs/$1/evidence/land_check_rest_release_$(echo $2|tr , _).txt 2>&1
rm -rf $A/lc/${1}_rel/headwd; echo LCREL_DONE
