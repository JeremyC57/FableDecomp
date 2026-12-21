#!/bin/bash
# kchain2.sh KIT ROWS TAG [rl] : like kchain.sh, but build, checks and gate run under ONE hold of PB1's tree lock (no HEAD move between build and gate)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1
bash $D/tools/lock.sh bash $D/tools/kchain2_inner.sh "$@"
