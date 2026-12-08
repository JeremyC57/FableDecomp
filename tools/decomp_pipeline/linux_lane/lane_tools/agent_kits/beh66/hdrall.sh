#!/bin/bash
# hdrall.sh <run>: hdrcheck2 on <run>/HEADERS -> logs/hdrcheck2.txt, includer proof -> logs/incproof_*
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; cd $W; python3 $T/coordinator/hdrcheck2.py $R/HEADERS > $R/logs/hdrcheck2.txt 2>&1; tail -3 $R/logs/hdrcheck2.txt
bash $A/tools/incproof.sh $R/HEADERS $R/logs/incproof
