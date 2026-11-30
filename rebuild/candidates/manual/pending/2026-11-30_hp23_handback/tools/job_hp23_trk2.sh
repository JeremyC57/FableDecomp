#!/usr/bin/env bash
# job_hp23_trk2.sh: rerun of the all-units tracker pair after the repo changed under the first run (REPO_CHANGED), then item 1 / item 2 / item 3
# alone against the same new base. Sequential.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23
bash $A/tools/trkpair.sh all $A/work/spec_all.json
bash $A/tools/trkpair.sh i1r $A/work/spec_i1.json
bash $A/tools/trkpair.sh i2r $A/work/spec_i2.json
bash $A/tools/trkpair.sh i3r $A/work/spec_i3.json
echo JOBDONE > $A/work/trk_all2.done
