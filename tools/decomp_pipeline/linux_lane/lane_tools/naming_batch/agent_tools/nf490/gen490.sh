#!/bin/bash
# gen490.sh <batch> <spec> [ENV=..]: background port490 generator run (clang only, no locks) -> work/gen_<batch>.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w22/agentNF490
cd $A && timeout 1800 env "${@:3}" python3 -u tools/port490.py "$1" "$2" > work/gen_$1.log 2>&1
echo EXIT $? >> work/gen_$1.log
