#!/usr/bin/env bash
# job_I.sh: batch gates for I1 then I3 (job_bat.sh), sequential.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w22/agentNF530
bash $A/tools/job_bat.sh I1 > $A/work/bat_I1.log 2>&1
bash $A/tools/job_bat.sh I3 > $A/work/bat_I3.log 2>&1
echo JOBDONE > $A/work/jobI.done
