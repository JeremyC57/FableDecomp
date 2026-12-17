#!/bin/bash
# replay of P4B_R7FIX at bb9b3bfa94 (land parent) with the tip respell_batch (46a7df2bfa); thin-row hunks of edits.patch left out
S=/tmp/claude-0/s/998039617953/scratchpad; export S; cd $S/wt_p4c1
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$S/wt_p4c1 W=$S/wt_p4c1; echo "FABLE_ROOT=$FABLE_ROOT AT=$(git rev-parse --short=10 HEAD)"
RB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py
git diff --quiet HEAD -- rebuild || { echo DIRTY; exit 1; }
rm -rf /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/out; python3 $RB prep /tmp/claude-0/s/998039617953/scratchpad/p4b/r7fix11/R7FIX.tsv /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/out --cache /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/census/cache 2>&1 | tail -3
git apply --exclude='*004b2510.cpp' --exclude='*004b3ce0.cpp' --exclude='*004b4260.cpp' --exclude='*004b4a10.cpp' /tmp/claude-0/s/998039617953/scratchpad/p4b/r7fix11/edits.patch || { echo APPLY_FAIL; exit 1; }
git status --short -- rebuild | wc -l
nice -n 5 python3 $RB build /tmp/claude-0/s/998039617953/scratchpad/p4b/r7fix11/R7FIX.tsv /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/out --headers --hand /tmp/claude-0/s/998039617953/scratchpad/p4b/r7fix11/HAND.tsv --kit-id P4B_R7FIX --cache /tmp/claude-0/s/998039617953/scratchpad/p4c/rp/census/cache 2>&1 | tail -15
echo BUILD_END
