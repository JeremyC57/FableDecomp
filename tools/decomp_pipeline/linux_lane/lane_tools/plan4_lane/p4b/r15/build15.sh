#!/bin/bash
# build15.sh : P4B_R14A at the tip: reset, prep (clean tree), gen15, build. Log build.out
S=/tmp/claude-0/s/998039617953/scratchpad; export S; D=$S/p4b/r15; cd $S/wt_p4b15
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b15 W=$S/wt_p4b15; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $D/out; python3 $RB prep $D/K.tsv $D/out 2>&1 | tail -3; cat $D/out/_work/LEFT.tsv 2>/dev/null
python3 $D/gen15.py $D/plan.tsv > $D/gen15.out || exit 1
nice -n 5 python3 $RB build $D/K.tsv $D/out --kit-id P4B_R14A 2>&1 | tail -25
git status --short | wc -l; echo BUILD_END
