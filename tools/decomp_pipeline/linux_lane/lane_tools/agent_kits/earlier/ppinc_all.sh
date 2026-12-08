#!/bin/bash
# ppinc_all.sh <header rel>: TRANSITIVE includer proof over rebuild/src AND rebuild/tests: each row whose #include closure reaches the header,
# preprocessed (clang -E -P, the row's own defines) with the worktree include tree and with $A/HEADERS first; prints counts + differing rows.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; h=$1
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
cd $W/rebuild/include
hs="$h"; prev=""
while [ "$hs" != "$prev" ]; do prev="$hs"; pat=$(echo $hs | tr ' ' '\n' | sed 's/[.]/[.]/g' | paste -sd'|'); hs=$( (echo $hs | tr ' ' '\n'; grep -rlE "#include \"($pat)\"" --include=*.h . | sed 's|^\./||') | sort -u | tr '\n' ' '); done
pat=$(echo $hs | tr ' ' '\n' | sed 's/[.]/[.]/g' | paste -sd'|')
grep -rlE "#include \"($pat)\"" $W/rebuild/src $W/rebuild/tests --include=*.cpp > $A/x/ppinc_rows.txt
one(){ CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
 a=$($CL -I $W/rebuild/include $1 2>&1 | md5sum); b=$($CL -I $A/HEADERS -I $W/rebuild/include $1 2>&1 | md5sum); [ "$a" != "$b" ] && echo "DIFF $1" || echo "same"; }
export -f one; export S A W
r=$(cat $A/x/ppinc_rows.txt | xargs -P 4 -I{} bash -c 'one {}')
echo "$r" | grep DIFF
echo "$h: headers-in-closure=$(echo $hs | wc -w) includer rows(src+tests)=$(wc -l < $A/x/ppinc_rows.txt) differing=$(echo "$r" | grep -c DIFF)"
