#!/bin/bash
# ppcheck.sh <run>: every rows/ and tests/ file preprocessed (clang -E, run overlay first) against the worktree's and the repo's rebuild/include
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_DEF56; R=$1; O=$R/HEADERS; [ -d $O ] || O=/nonexistent
CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include"
for f in $R/rows/*.cpp $R/tests/*.cpp; do [ -f $f ] || continue
  a=$($CL -I $O -I $W/rebuild/include $f 2>&1 | md5sum); b=$($CL -I $O -I /home/user/FableDecomp/rebuild/include $f 2>&1 | md5sum)
  [ "$a" == "$b" ] && echo "same $(basename $f)" || echo "DIFF $(basename $f)"; done
