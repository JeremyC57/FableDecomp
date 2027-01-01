#!/bin/bash
bash /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1B/chain.sh
[ -z "$(cd /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_gen && git status --porcelain)" ] && bash /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/kit_C_STRONG_1D/chain.sh || echo "1D not started or failed"
