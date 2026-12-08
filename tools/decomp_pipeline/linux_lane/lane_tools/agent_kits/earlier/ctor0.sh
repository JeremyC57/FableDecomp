#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# ctor0.sh <batch dir>: count default-ctor declarations of each row's class in the preprocessed row (R1 gate: must be 0)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32
for f in $1/src/*.cpp; do c=$(basename $f | sed 's/_Alloc_.*//'); c=${c#NUISystem}
 n=$(clang++ -E -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $f 2>/dev/null | grep -cE "(^|[^~:A-Za-z0-9_])$c\s*\(\s*(void)?\s*\)\s*(;|\{|:)")
 echo "$n $(basename $f)"; done
