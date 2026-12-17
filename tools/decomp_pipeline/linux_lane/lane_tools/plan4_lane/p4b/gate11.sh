#!/bin/bash
# gate.sh KIT OUT : reset + place the kit, run its land_check.sh into OUT (log OUT.log); one gate at a time in this lane
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S
bash $S/p4b/reset11.sh $1 || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b11 W=$S/wt_p4b11; cd $FABLE_ROOT
{ echo "FABLE_ROOT=$FABLE_ROOT GATED_AT=$(git rev-parse --short=10 HEAD)"; df -h / | tail -1; nice -n 5 bash rebuild/candidates/manual/pending/2026-12-15_plan3/$1/land_check.sh $2; } > $2.log 2>&1
echo "rc=$?"; tail -3 $2.log
