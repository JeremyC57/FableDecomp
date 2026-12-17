#!/bin/bash
# build19c.sh : P4B_R19A at the tip: reset, prep (clean tree), gen19p (pair), build. Log build.out
S=/tmp/claude-0/s/998039617953/scratchpad; export S; D=$S/p4b/r19/e; cd $S/wt_p4b19
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b19 W=$S/wt_p4b19; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $D/out; python3 $RB prep $D/K.tsv $D/out 2>&1 | tail -3; cat $D/out/_work/LEFT.tsv 2>/dev/null
python3 $S/p4b/r19/gen19p.py $D/plan.tsv > $D/gen19p.out || exit 1
nice -n 5 python3 $RB build $D/K.tsv $D/out --kit-id P4B_R19A 2>&1 | tail -30
git status --short | wc -l; echo BUILD_END
