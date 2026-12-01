#!/usr/bin/env bash
# job_p.sh <tag> <addr...>: witness501s grade_src of the new CIntelligentPointer row sources (no header overlay: no header edited), sequential.
B=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37
tag=$1; shift
for a in "$@"; do
  g=$(grep -m1 '^// Leaf:' $B/rows/ip/$a.cpp | awk '{print $3}')
  bash $B/tools/job_gsrc.sh $tag $a $B/rows/ip/$a.cpp "$g"
done
echo JOBDONE > $B/work/$tag.done
