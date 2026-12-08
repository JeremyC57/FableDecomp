#!/bin/bash
# pc.sh <run> <rows...>: clang -fsyntax-only on rows/<a>.cpp and tests/<a>_test.cpp (overlay = <run>/HEADERS)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_BEH66; R=$1; shift
for a in "$@"; do for f in $R/rows/$a.cpp $R/tests/${a}_test.cpp; do [ -f $f ] || continue
 out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $R/HEADERS -I $W/rebuild/include $f 2>&1)
 [ -n "$out" ] && { echo "FAIL $f"; echo "$out" | grep error | head -6; } || echo "OK $(basename $f)"; done; done
