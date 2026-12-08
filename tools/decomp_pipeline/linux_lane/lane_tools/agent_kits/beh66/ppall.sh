#!/bin/bash
# ppall.sh: every landed row source (rebuild/src/compiled) that includes, directly or not, an overlay header, preprocessed (clang -E -P) with and
# without $A/HEADERS: identical output expected (the opt-ins change nothing for existing includers). Writes $A/ppall.txt.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
cd $W/rebuild/src/compiled; pat=$(ls $A/HEADERS/engine | sed 's/\./\\./g' | tr '\n' '|' | sed 's/|$//')
fs=$(grep -rlE "#include \"engine/($pat)\"" . ; grep -rlE '#include "engine/(CAIStateGroupBase|CThing|CThingGameObject|CThingCreatureBase)\.h"' . ) 
fs=$(echo "$fs" | sort -u); n=0; d=0; e=0
for f in $fs; do b=$($CL -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $f 2>/dev/null) || { e=$((e+1)); }; a=$($CL -I $W/rebuild/include $f 2>/dev/null); n=$((n+1)); [ "$a" = "$b" ] || { d=$((d+1)); echo "DIFF $f"; }; done > $A/ppall.txt
echo "files=$n differ=$d overlay_pp_errors=$e" >> $A/ppall.txt
