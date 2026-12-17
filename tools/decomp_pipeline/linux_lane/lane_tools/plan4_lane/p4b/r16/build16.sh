#!/bin/bash
# build16.sh : P4B_R16A at the tip: reset, prep (clean tree), header patch, gen16, build --headers. Log build.out
S=/tmp/claude-0/s/998039617953/scratchpad; export S; D=$S/p4b/r16; cd $S/wt_p4b16
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b16 W=$S/wt_p4b16; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $D/out; python3 $RB prep $D/K.tsv $D/out 2>&1 | tail -3; cat $D/out/_work/LEFT.tsv 2>/dev/null
git apply $D/cdefpointer.patch || { echo PATCH_FAIL; exit 1; }
python3 $D/gen16.py $D/plan.tsv > $D/gen16.out || exit 1
nice -n 5 python3 $RB build $D/K.tsv $D/out --kit-id P4B_R16A --headers 2>&1 | tail -25
git status --short | wc -l; echo BUILD_END
