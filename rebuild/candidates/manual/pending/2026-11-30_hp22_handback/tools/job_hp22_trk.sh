#!/usr/bin/env bash
# job_hp22_trk.sh: tracker pairs for item 2 alone and for both units together. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22
bash $A/tools/trkpair.sh i2 $A/work/spec_i2.json
bash $A/tools/trkpair.sh all $A/work/spec_all.json
echo JOBDONE > $A/work/trk_all.done
