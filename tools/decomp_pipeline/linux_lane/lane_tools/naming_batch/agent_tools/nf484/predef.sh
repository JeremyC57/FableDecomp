#!/usr/bin/env bash
# predef.sh <targets file>: clang precheck of each definer's HEAD source (D_<addr>), then VC7.1 objects of the passing ones (defobj.py)
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF484; ok=""
for a in $(cat $1); do s=$(python3 $W/tools/src.py $a | awk '{print $2}'); r=$(python3 $W/tools/nf.py pre D_$a $s nw | awk '{print $3}'); [ "$r" = PASS ] && ok="$ok $a" || echo "PREFAIL $a"; done
timeout 900 python3 $W/tools/defobj.py $ok
