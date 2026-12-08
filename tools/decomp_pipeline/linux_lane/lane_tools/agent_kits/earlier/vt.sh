#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# vt.sh <dir>: compile <dir>/row.cpp (cl1) then vtmi on the object
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50; D=$1
CLT=280 bash $A/gen/cl1.sh $D/row.cpp $D/o > $D/cl.log 2>&1; tail -1 $D/cl.log
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done; cd $W; W=$W timeout 300 python3 $A/gen/vtmi.py $D/o/row.obj > $D/vt.txt 2>&1; grep -c BAD $D/vt.txt
