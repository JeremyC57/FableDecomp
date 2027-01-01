#!/bin/bash
# run.sh KIT : as U3b/run.sh, without --headers (no header is changed)
sed 's/ --headers --kit-id/ --kit-id/' /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/U3b/run.sh > /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/F5/run_.sh
bash /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/F5/run_.sh $1
