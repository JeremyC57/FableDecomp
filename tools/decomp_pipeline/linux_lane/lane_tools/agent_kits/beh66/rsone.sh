#!/bin/bash
# rsone.sh <rundir> <addr> <new symbol>: compile orig/<a>.cpp (HEAD) and rows/<a>.cpp (respelt) the vland way, then objsec under self old->new.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; a=$2; new=$3; old=$OLD; [ -z "$old" ] && old=$(python3 -c "import json;print(json.load(open('$A/trk/rec.json'))['$a']['self_leaf'])"); [ -z "$old" ] && old=$(awk -F'\t' -v a=$a '$1==a{print $2}' $W/rebuild/oracles/self_symbols.tsv | head -1); [ -z "$old" ] && old=$(python3 -c "import json;print([e['leaf'] for e in json.load(open('$R/head/payload.json'))['result']['authored'] if e['address']=='$a'][0])")
O=$A/work/$(basename $R)/obj; mkdir -p $O
[ -f $O/h_$a.obj ] || $A/tools/clc.sh $R/orig/$a.cpp $O/h_$a.obj || { echo "$a HEAD_COMPILE_FAIL"; exit 1; }
rm -f $O/n_$a.obj; $A/tools/clc.sh $R/rows/$a.cpp $O/n_$a.obj || { echo "$a NEW_COMPILE_FAIL"; exit 1; }
nd=$(llvm-objdump -t $O/n_$a.obj 2>/dev/null | grep -cF " $new")
r=$(python3 $T/naming_batch/agent_tools/nf314/objsec.py $O/h_$a.obj $O/n_$a.obj  "$old=$new" $RENX | tail -2 | tr '\n' ' ')
echo "$a old=$old new_defined=$nd objsec: $r"
