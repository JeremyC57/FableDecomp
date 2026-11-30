#!/usr/bin/env bash
# job_trk2.sh: tracker dry runs (HEAD baseline, then the item 1 unit spec), sequential, no compile beside them.
/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29/tools/job_trk.sh head41 -
/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29/tools/job_trk.sh i1 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29/work/spec_i1.json
echo JOBDONE > /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29/work/trk2.done
