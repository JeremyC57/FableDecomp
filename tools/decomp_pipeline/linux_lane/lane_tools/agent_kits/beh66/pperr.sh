#!/bin/bash
# pperr.sh <overlay> <src>: prints "ERR <src>" when clang -E fails with the overlay
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_BEH66
cd $(dirname $2); clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $1 -I $W/rebuild/include $2 >/dev/null 2>&1 || echo "ERR $2"
