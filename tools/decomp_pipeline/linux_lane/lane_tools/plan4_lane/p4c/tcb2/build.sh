#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; K=$S/p4c/tcb2; cd $S/wt_p4c10
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export C32X_CC_TIMEOUT=400; export FABLE_ROOT=$S/wt_p4c10 W=$S/wt_p4c10; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $K/out; python3 $RB prep $K/TCB2.tsv $K/out --cache $S/census/cache 2>&1 | tail -8
[ "$1" = prep ] && exit 0
git apply $K/edits.patch || { echo PATCH_FAIL; exit 1; }
nice -n 5 python3 $RB build $K/TCB2.tsv $K/out --kit-id P5C_TCB_2 --headers --cache $S/census/cache 2>&1 | tail -40
echo BUILD_END
