#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; N=$S/p4c/ngc; cd $S/wt_p4c4
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c4 W=$S/wt_p4c4; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $N/out; python3 $RB prep $N/NGC.tsv $N/out --cache $N/mirror 2>&1 | tail -3
git apply $N/edits.patch || { echo PATCH_FAIL; exit 1; }
git status --short | wc -l
nice -n 5 python3 $RB build $N/NGC.tsv $N/out --kit-id P5C_NGC_1 --cache $N/mirror 2>&1 | tail -25
echo BUILD_END
