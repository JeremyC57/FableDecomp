#!/usr/bin/env bash
# job_b1g.sh: witness501s grade_src of 0x004784E4, HEAD source + HEAD self (tag h1) and new source + new self (tag g1). Sequential.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
cd /home/user/FableDecomp; A=$S/w22/agentNF530
bash $A/hptools/job_gsrc.sh h1 004784e4 $A/batches/B1/orig/004784e4.cpp '?CAppearanceModifierScalingDef_Transfer@@YIXPAVCVillagerInteractionsDef@@PAXPAVCPersistContext@@@Z'
bash $A/hptools/job_gsrc.sh g1 004784e4 $A/batches/B1/rows/004784e4.cpp '?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z'
echo JOBDONE > $A/work/b1g.done
