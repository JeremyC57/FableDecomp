#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# chk.sh <batch dir>: clang syntax pre-check of every row source; exit 1 if any fails
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32
rc=0
for f in $1/src/*.cpp; do
  out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $f 2>&1)
  if [ -n "$out" ]; then echo "FAIL $(basename $f)"; echo "$out" | grep -E 'error' | head -5; rc=1; else echo "ok   $(basename $f)"; fi
done
exit $rc
