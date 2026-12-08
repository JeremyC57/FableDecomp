#!/bin/bash
# clc.sh <src> <obj> [flags]: clang pre-check, then clc.py under timeout 150 (a hung cl is killed by timeout's own process group).
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
src=$1; obj=$2; shift 2
out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -Wno-error=address-of-temporary -isystem $S/wine/vc71rtm/include -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $src 2>&1 | grep error | head -5)
[ -n "$out" ] && { echo "CLANG_FAIL $out"; exit 1; }
FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS} timeout 150 python3 $A/tools/clc.py $src $obj "$@"
