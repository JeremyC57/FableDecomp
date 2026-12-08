#!/bin/bash
# ppincluders.sh <header rel, e.g. engine/X.h>: every landed row (rebuild/src) whose include closure reaches the header, preprocessed (clang -E,
# the row's own defines) with the worktree headers and with $A/HEADERS first; prints counts and any differing row.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; h=$1
cd $W/rebuild/include
hs="$h"; prev=""
while [ "$hs" != "$prev" ]; do prev="$hs"; pat=$(echo $hs | tr ' ' '\n' | sed 's/[.]/[.]/g' | paste -sd'|'); hs=$( (echo $hs | tr ' ' '\n'; grep -rlE "#include \"($pat)\"" --include=*.h . | sed 's|^\./||') | sort -u | tr '\n' ' '); done
pat=$(echo $hs | tr ' ' '\n' | sed 's/[.]/[.]/g' | paste -sd'|')
rows=$(grep -rlE "#include \"($pat)\"" $W/rebuild/tests --include=*.cpp)
n=0; d=0; CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
for r in $rows; do n=$((n+1)); a=$($CL -I $W/rebuild/include $r 2>/dev/null | md5sum); b=$($CL -I ${HOV:-$A/HEADERS} -I $W/rebuild/include $r 2>/dev/null | md5sum); [ "$a" != "$b" ] && { d=$((d+1)); echo "DIFF $r"; }; done
echo "$h: headers-in-closure=$(echo $hs | wc -w) includer rows=$n differing=$d"
