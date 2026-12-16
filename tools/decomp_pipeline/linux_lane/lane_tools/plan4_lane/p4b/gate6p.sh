#!/bin/bash
# gate.sh KIT OUT : reset + place the kit, run its land_check.sh into OUT (log OUT.log); one gate at a time in this lane
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S
bash $S/p4b/reset6.sh $1 || exit 1
for p in $S/p4b/kits/P4B_TOOLS_PROC2/patches/*.patch; do git -C $S/wt_p4b6 apply $p || { echo PATCH_FAIL; exit 1; }; done
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b6 W=$S/wt_p4b6; cd $FABLE_ROOT
{ echo "FABLE_ROOT=$FABLE_ROOT PROC2_PATCHED GATED_AT=$(git rev-parse --short=10 HEAD)"; df -h / | tail -1; nice -n 5 bash rebuild/candidates/manual/pending/2026-12-15_plan3/$1/land_check.sh $2; } > $2.log 2>&1
echo "rc=$?"; tail -3 $2.log
