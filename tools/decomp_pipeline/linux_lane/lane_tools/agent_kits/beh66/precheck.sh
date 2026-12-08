#!/bin/bash
# precheck.sh <batchdir>: clang -fsyntax-only on every src/*.cpp (not tests) and tests.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_BEH66
rc=0
for f in $1/src/*.cpp; do
  out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $f 2>&1)
  if [ -n "$out" ]; then echo "FAIL $f"; echo "$out" | head -8; rc=1; fi
done
[ $rc = 0 ] && echo PRECHECK_OK
exit $rc
