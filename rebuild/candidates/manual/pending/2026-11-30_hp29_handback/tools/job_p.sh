#!/usr/bin/env bash
# job_p.sh <tag> <addr...>: witness501s grade_src of the new CIntelligentPointer row sources (no header overlay: no header edited), sequential.
B=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29
tag=$1; shift
for a in "$@"; do
  g=$(grep -m1 '^// Leaf:' $B/rows/ip/$a.cpp | awk '{print $3}')
  bash $B/tools/job_gsrc.sh $tag $a $B/rows/ip/$a.cpp "$g"
done
echo JOBDONE > $B/work/$tag.done
