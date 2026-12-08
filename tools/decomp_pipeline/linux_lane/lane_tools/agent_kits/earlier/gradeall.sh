#!/bin/bash
for r in "$@"; do VS="new" bash /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF50/gen/grade_run2.sh $r > /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF50/runwork/${r}_grade.out 2>&1; done
echo GRADES_DONE
