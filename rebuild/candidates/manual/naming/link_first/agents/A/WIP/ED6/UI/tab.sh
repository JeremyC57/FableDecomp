#!/bin/bash
# tab.sh : compiles w/leftrows at the head (one at a time) and lists its functions
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
bash $K/L1/tc.sh w/leftrows; python3 $K/L3/own.py w/leftrows -v > w/leftrows/own.txt; echo "$(grep -c 'EQUAL targets ok' w/leftrows/own.txt) equal, $(grep -vc 'EQUAL targets ok' w/leftrows/own.txt) not"
