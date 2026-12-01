#!/usr/bin/env bash
# job_trk2.sh: tracker dry runs (HEAD baseline, then the item 1 unit spec), sequential, no compile beside them.
/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37/tools/job_trk.sh head41 -
/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37/tools/job_trk.sh i1 /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37/work/spec_i1.json
echo JOBDONE > /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37/work/trk2.done
