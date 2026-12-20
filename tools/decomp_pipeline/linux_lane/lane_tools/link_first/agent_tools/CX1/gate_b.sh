#!/bin/bash
# gate_b.sh KIT : gd_gate a hand (header-only) kit in the second worktree $S/wt_cx1b (main's grant 2026-12-20); log gate/KIT.log
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/p9_cx1/env.sh; export FABLE_ROOT=$S/wt_cx1b W=$S/wt_cx1b FABLE_TOOLS_REPO=$T; cd $S/p9_cx1
echo "=== gate_b $1 $(date +%T)"; nice -n 10 bash $FABLE_GATE_SLOT $P/autoport/gd_gate.sh $1 2>&1 | tail -3; echo GATE_B_DONE
