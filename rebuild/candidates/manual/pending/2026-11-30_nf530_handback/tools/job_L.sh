#!/usr/bin/env bash
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w22/agentNF530
bash $A/tools/job_link.sh I1 009ad4a0 > $A/work/link_I1.log 2>&1
bash $A/tools/job_link.sh I3 00458c66 > $A/work/link_I3.log 2>&1
bash $A/tools/job_ng.sh I1 > $A/work/ng_I1.log 2>&1
bash $A/tools/job_ng.sh I3 > $A/work/ng_I3.log 2>&1
echo JOBDONE > $A/work/jobL.done
