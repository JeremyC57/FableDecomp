#!/bin/bash
# cpre.sh <run> [addr...]: clang -fsyntax-only on rows/<a>.cpp with the run's HEADERS overlay
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_BEH66; R=$1; shift
L="$*"; [ -z "$L" ] && L=$(cat $R/rows.txt)
for a in $L; do out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $R/HEADERS -I $W/rebuild/include $R/rows/$a.cpp 2>&1); [ -n "$out" ] && { echo "FAIL $a"; echo "$out" | grep error | head -6; } || echo "OK $a"; done
