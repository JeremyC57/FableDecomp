#!/bin/bash
# ccheck.sh <src>...: clang syntax pre-check only (VC7.1 include path, overlay HOVL or $A/HEADERS, worktree include). Prints OK/FAIL per file, first errors.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
for src in "$@"; do out=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -Wno-error=address-of-temporary -isystem $S/wine/vc71rtm/include -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $src 2>&1 | grep error | head -3 | cut -c1-200); [ -n "$out" ] && echo "FAIL $src $out" || echo "OK $src"; done
