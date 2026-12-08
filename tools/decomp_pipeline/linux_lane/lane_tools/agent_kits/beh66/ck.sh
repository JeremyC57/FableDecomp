#!/bin/bash
# ck.sh <overlay> <files...>: clang -fsyntax-only (vc71 CRT include) per file
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_BEH66; O=$1; shift
for f in "$@"; do out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $O -I $W/rebuild/include $f 2>&1 | grep -E 'error' | head -4); [ -n "$out" ] && echo "FAIL $(basename $f): $out" || echo "OK $(basename $f)"; done
