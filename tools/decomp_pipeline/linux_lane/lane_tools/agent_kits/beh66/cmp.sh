#!/bin/bash
# cmp.sh <src.cpp> <leafsym> <hexaddr> <len> [cl flags]: compile (clang pre-check + cl /O2), compare leaf with retail; on DIFF print a diff.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
src=$1; leaf=$2; a=$3; len=$4; shift 4
obj=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/cmp_$a.obj; rm -f $obj
/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/clc.sh $src $obj "$@" || exit 1
python3 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/rc.py $obj "$leaf" $a $len; rc=$?
if [ $rc = 1 ]; then
  objdump -D -b binary -m i386 -M intel --no-show-raw-insn /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/o.bin | tail -n +8 | sed 's/^ *[0-9a-f]*:\t//' > /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/o.txt
  objdump -D -b binary -m i386 -M intel --no-show-raw-insn /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/r.bin | tail -n +8 | sed 's/^ *[0-9a-f]*:\t//' > /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/r.txt
  diff /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/o.txt /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch/r.txt | head -${NDIFF:-30}
fi
