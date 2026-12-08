#!/bin/bash
# cmpp.sh <src.cpp> <leafsym> <hexaddr> <len> [cl flags]: parallel-safe cmp.sh (all scratch in the source's directory)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
src=$(readlink -f $1); leaf=$2; a=$3; len=$4; shift 4
D=$(dirname $src); export SCR=$D; obj=$D/cmp_$a.obj; rm -f $obj
/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/clc.sh $src $obj "$@" || exit 1
python3 /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/rcp.py $obj "$leaf" $a $len; rc=$?
if [ $rc = 1 ]; then
  for x in o r; do objdump -D -b binary -m i386 -M intel --no-show-raw-insn $D/$x.bin | tail -n +8 | sed 's/^ *[0-9a-f]*:\t//' > $D/$x.txt; done
  diff $D/o.txt $D/r.txt | head -${NDIFF:-30}
fi
