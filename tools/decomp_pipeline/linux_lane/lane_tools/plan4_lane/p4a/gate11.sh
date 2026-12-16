#!/bin/bash
# gate.sh KIT OUT : the shared kit gate on wt_p4a
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wine/env.sh >/dev/null 2>&1
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
export FABLE_ROOT=$S/wt_p4a11 W=$S/wt_p4a11
cd $FABLE_ROOT
echo FABLE_ROOT=$FABLE_ROOT
echo GATED_AT=$(git rev-parse --short=10 HEAD)
bash rebuild/candidates/manual/pending/2026-12-15_plan3/$1/land_check.sh $2
