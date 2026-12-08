#!/bin/bash
# ppsub.sh <egrep pattern of included headers> <out>: landed sources including a matching engine header, preprocessed with / without $A/HEADERS.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
cd $W/rebuild/src/compiled; n=0; d=0; e=0
for f in $(grep -rlE "#include \"engine/($1)\"" . | sort -u); do b=$($CL -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $f 2>/dev/null) || e=$((e+1)); a=$($CL -I $W/rebuild/include $f 2>/dev/null); n=$((n+1)); [ "$a" = "$b" ] || { d=$((d+1)); echo "DIFF $f"; }; done > $2
echo "files=$n differ=$d overlay_pp_errors=$e" >> $2
