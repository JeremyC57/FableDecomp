#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; D=$S/p4b/r21/d; cd $S/wt_p4b21
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b21 W=$S/wt_p4b21; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
nice -n 5 python3 $RB build $D/K.tsv $D/out --kit-id P4B_R21D 2>&1 | tail -40
git status --short | wc -l; echo BUILD_END
