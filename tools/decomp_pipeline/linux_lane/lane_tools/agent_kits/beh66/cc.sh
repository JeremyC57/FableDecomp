#!/bin/bash
# cc.sh <row.cpp>...: clang -fsyntax-only pre-check with the overlay
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
for f in "$@"; do echo "== $(basename $f)"; clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include "$f" 2>&1 | grep -E 'error' | head -8; done
