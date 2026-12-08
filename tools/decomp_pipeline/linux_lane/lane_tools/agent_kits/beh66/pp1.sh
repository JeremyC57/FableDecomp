#!/bin/bash
# pp1.sh <overlay dir> <src.cpp>: prints "SAME|DIFF|ERR <src>" comparing clang -E -P with and without the overlay
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_BEH66
CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
cd $(dirname $2)
b=$($CL -I $1 -I $W/rebuild/include $2 2>/dev/null | md5sum) ; rb=${PIPESTATUS[0]}
a=$($CL -I $W/rebuild/include $2 2>/dev/null | md5sum)
if [ "$a" = "$b" ]; then echo "SAME $2"; else echo "DIFF $2"; fi
