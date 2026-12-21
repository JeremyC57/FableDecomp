#!/bin/bash
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
while pgrep -f prunelist.sh >/dev/null; do sleep 20; done
bash $S/p9_pb1/tools/prunelist.sh $S/p9_pb1/survey/k1c.tsv
