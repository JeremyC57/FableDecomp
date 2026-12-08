#!/bin/bash
# hdr.sh <run>: hdrcheck2 + includer proof for the run's HEADERS -> logs/hdrcheck2.txt, logs/incproof_*
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; cd $W && python3 $T/coordinator/hdrcheck2.py $R/HEADERS > $R/logs/hdrcheck2.txt 2>&1
grep -o "[A-Z_0-9]*=[a-zA-Z]*" $R/logs/hdrcheck2.txt | grep -v "=same" | head; grep -c "^CHANGED\|^NEW" $R/logs/hdrcheck2.txt
bash $A/tools/incproof.sh $R/HEADERS $R/logs/incproof
