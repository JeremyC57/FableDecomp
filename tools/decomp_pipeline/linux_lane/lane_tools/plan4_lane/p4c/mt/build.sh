#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; M=$S/p4c/mt; cd $S/wt_p4c1
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c1 W=$S/wt_p4c1; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $M/out; python3 $RB prep $M/MT.tsv $M/out --cache $S/p4c/rd/cache 2>&1 | tail -3
git apply $M/edit.patch || { echo APPLY_FAIL; exit 1; }
nice -n 5 python3 $RB build $M/MT.tsv $M/out --kit-id P5C_MT_1 --cache $S/p4c/rd/cache 2>&1 | tail -8
echo BUILD_END
