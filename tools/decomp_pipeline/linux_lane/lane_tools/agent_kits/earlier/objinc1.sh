#!/bin/bash
# objinc1.sh <row.cpp> <overlay> <workroot>: compile a landed row with the worktree headers and with <overlay> first (row's // Flags:), objeq the two
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; T=$S/w23/wt_DEF32/tools/decomp_pipeline/linux_lane/lane_tools
f=$1; ov=$2; wr=$3; a=$(basename $f .cpp | grep -o '[0-9a-f]\{8\}$'); [ -z "$a" ] && a=$(basename $f .cpp)
fl=$(grep -m1 -E '^// Flags: ' $f | sed 's#^// Flags: ##' | tr ' ' '\n' | grep -vxE '/O2|/Oy|/W3|none' | tr '\n' ' ')
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
d=$wr/$a; rm -rf $d; mkdir -p $d
HOV=$A/x/emptyov bash ${CL1:-$A/gen/cl1.sh} $f $d/h $fl > $d/h.log 2>&1
HOV=$ov bash ${CL1:-$A/gen/cl1.sh} $f $d/n $fl > $d/n.log 2>&1
if [ -f $d/h/row.obj ] && [ -f $d/n/row.obj ]; then r=$(OBJEQ_WORK=$d/eq bash $T/coordinator/objeq.sh $d/h/row.obj $d/n/row.obj | tr '\n' ' '); else r="NOOBJ h=$([ -f $d/h/row.obj ] && echo y || echo n) n=$([ -f $d/n/row.obj ] && echo y || echo n)"; fi
echo "$a $r flags=[$fl]"
rm -rf $d/h/row.dis $d/n/row.dis $d/eq
