#!/bin/bash
# cpc.sh <run> <addr>...: clang syntax pre-check with the run overlay
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; shift; O=$R/HEADERS; [ -d $O ] || O=$A/emptyovl
for a in "$@"; do out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $O -I $W/rebuild/include $R/rows/$a.cpp 2>&1 | grep error); echo "== $a $(echo -n "$out" | grep -c .)"; echo "$out" | head -4 | cut -c1-300; done
