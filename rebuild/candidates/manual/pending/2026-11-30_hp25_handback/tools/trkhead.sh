#!/usr/bin/env bash
# trkhead.sh <tag>: HEAD tracker baseline only (trk_sandbox.py, no spec), for the rec dump.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; T=$W/work/trk
timeout 900 python3 -I -B $W/tools/trk_sandbox.py $T/$1 > $T/$1.log 2>&1
echo "DONE rc=$?" >> $T/$1.log
