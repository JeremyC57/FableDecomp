#!/bin/bash
S=/tmp/claude-0/s/998039617953/scratchpad; export S; D=$S/p4b/r22/c; cd $S/wt_p4b22
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4b22 W=$S/wt_p4b22; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
nice -n 5 python3 $RB build $D/K.tsv $D/out --hand $D/HAND.tsv --kit-id P4B_R22C 2>&1 | tail -40
git status --short | wc -l; echo BUILD_END
