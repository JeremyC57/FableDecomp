#!/bin/bash
# clg.sh <file>...: clang syntax gate (overlay $A/HEADERS first)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF50; W=$S/w23/wt_DEF50
for f in "$@"; do o=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I ${HOV:-$A/HEADERS} -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $f 2>&1 | grep "error" | grep -v "fable_string.h:495:150" | grep -v "^1 error generated" | grep -v "errors generated"); [ -n "$o" ] && { echo "CLANG FAIL $f"; echo "$o" | head -5; } || echo "ok $(basename $f)"; done
