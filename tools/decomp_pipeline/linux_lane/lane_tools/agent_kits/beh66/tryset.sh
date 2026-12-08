#!/bin/bash
# tryset.sh <batchdir> <addr> <defines,...>: write the row with these defines (EXTRA_INC honoured) and print clang's errors
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
python3 $A/tools/mkrow.py $1 $2 $3 >/dev/null || exit 1
clang++ -fsyntax-only -isystem $S/wine/vc71rtm/include -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $1/src/$2.cpp 2>&1 | grep -E 'error|note: unimpl' | sed 's#.*/engine/#engine/#' | cut -c1-200 | head -4
