#!/bin/bash
# run_kt.sh KIT...: behaviour tests of built kits (kit_tests.py) in the coordinator's worktree, log into the kit
export GEN4_WT=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_coord
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/gen4/env.sh
export W=$GEN4_WT FABLE_ROOT=$GEN4_WT
for k in $*; do nice -n 5 python3 $S/kit_tests.py $k > $S/codex_review/kits/$k/logs/kit_tests.log 2>&1; done
