#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; D=$S/p4b/r21/d; cd $S/wt_p4b21
git reset -q --hard; git clean -fdq -- rebuild tools ghidra_out; git fetch -q origin FullDecomp; git checkout -q --detach origin/FullDecomp
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b21 W=$S/wt_p4b21; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
rm -rf $D/out; python3 $RB prep $D/K.tsv $D/out --auto 2>&1 | tail -8; wc -l $D/out/_work/LINES.tsv $D/out/_work/LEFT.tsv; git status --short | wc -l
