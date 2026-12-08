#!/bin/bash
# ppinc.sh <overlay> <file>: md5 of clang -E with and without the overlay; prints "same|DIFF file"
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_DEF50
CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
a=$($CL -I $1 -I $W/rebuild/include $2 2>&1 | grep -v "^\s*$" | md5sum); b=$($CL -I $W/rebuild/include $2 2>&1 | grep -v "^\s*$" | md5sum)
[ "$a" == "$b" ] && echo "same $2" || echo "DIFF $2"
