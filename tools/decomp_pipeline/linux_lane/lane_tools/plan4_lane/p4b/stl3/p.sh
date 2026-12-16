#!/bin/bash
# p.sh ADDR [NEWSELF]: probe port/ADDR.cpp
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/wt_p4b7
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b7 W=$S/wt_p4b7
python3 -I $S/p4b/stl3/probe.py $1 $S/p4b/stl3/port/$1.cpp $2 2>&1 | grep -v "^\s*$" | grep -v "warning C4" | tail -${T:-8} | cut -c1-400
