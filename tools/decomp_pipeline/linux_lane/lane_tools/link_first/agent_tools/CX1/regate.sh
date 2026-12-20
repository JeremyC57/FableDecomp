#!/bin/bash
# regate.sh KIT... : re-run gd_gate + post_gate on existing kit outputs (after hand edits to EXPECTED_MOVES / MANIFEST_RELABEL)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; export FABLE_TOOLS_REPO=$T; cd $S/p9_cx1
for KIT in "$@"; do KD=kits/$KIT; echo "=== regate $KIT $(date +%T)"; python3 tools/finish_cx1.py $KIT $KD > /dev/null
  nice -n 10 bash $FABLE_GATE_SLOT $P/autoport/gd_gate.sh $KIT 2>&1 | tail -2; tools/post_gate.sh $KIT $KD | head -3; done
echo REGATE_DONE
