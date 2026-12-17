#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; M=$S/p4c/heap; cd $S/wt_p4c2
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp || exit 1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c2 W=$S/wt_p4c2; echo "AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $M/out; python3 $RB prep $M/HEAP.tsv $M/out --cache $S/p4c/rd/cache 2>&1 | tail -3
bash $M/edit.sh || { echo EDIT_FAIL; exit 1; }
git status --short | head -30
nice -n 5 python3 $RB build $M/HEAP.tsv $M/out --kit-id P5C_HEAP_1 --cache $S/p4c/rd/cache 2>&1 | tail -12
echo BUILD_END
