#!/usr/bin/env bash
# job_hp23_trk.sh: tracker pairs for item 3 alone and for all three units together (REPO_STABLE checks inside trkpair.sh). Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
bash $A/tools/trkpair.sh i3 $A/work/spec_i3.json
bash $A/tools/trkpair.sh all $A/work/spec_all.json
echo JOBDONE > $A/work/trk_all.done
