#!/bin/bash
# dry.sh KIT OUT "addrs" : reset + place the kit, run the tracker dry run (names14 dry_check.sh: steps 0-3n then the tracker) into OUT
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S
bash $S/p4b/reset3.sh $1 || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b3 W=$S/wt_p4b3; cd $FABLE_ROOT
{ echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"; DRYREC="$3" bash $S/names14/dry/dry_check.sh rebuild/candidates/manual/pending/2026-12-15_plan3/$1 $2; } > $2.log 2>&1
echo "rc=$?"; tail -25 $2.log
cd $FABLE_ROOT; git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out
