#!/bin/bash
# ppchk.sh <file>: clang -E (line markers kept): INC if any marker names CSubDefClassBase.h, EMB if the text defines class CSubDefClassBase, ERR on failure
f=$1; o=$(clang++ -E -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -D_USE_ANSI_CPP -isystem /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wine/vc71rtm/include -I /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_DEF51/rebuild/include $f 2>/dev/null) || { echo "ERR $f"; exit; }
i=$(echo "$o" | grep -c '^# [0-9]* ".*CSubDefClassBase\.h"'); e=$(echo "$o" | grep -c 'class CSubDefClassBase *: *public CDefClassBase')
echo "inc=$i emb=$e $f"
