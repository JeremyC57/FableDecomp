#!/usr/bin/env bash
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w22/agentNF530
bash $A/tools/job_bat.sh I2 > $A/work/bat_I2.log 2>&1
bash $A/tools/job_link.sh I2 008cc3f0 > $A/work/link_I2.log 2>&1
bash $A/tools/job_ng.sh I2 > $A/work/ng_I2.log 2>&1
echo JOBDONE > $A/work/jobI2.done
