#!/bin/bash
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_pb1
sleep 120; while pgrep -f "tools/q12.sh" >/dev/null; do sleep 30; done
bash tools/kchain.sh PB1_HDRHOME_3 10 h5
