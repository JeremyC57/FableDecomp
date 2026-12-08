#!/bin/bash
# clnm.sh <file>: clang -O0 object; prints "D <file>" if it defines map<unsigned long,long>'s ~_Rb_tree / clear / _M_erase, "CF <file>" if clang fails
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_DEF50; o=$S/w23/agentDEF50/x/clo/$(basename $1 .cpp).o
clang++ -c -O0 -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $W/rebuild/include -I $W/rebuild/src/compiled $1 -o $o 2>/dev/null || { echo "CF $1"; exit; }
llvm-nm $o 2>/dev/null | grep -qE ' [TtWw] (\?\?1|\?clear@|\?_M_erase@)\?\$_Rb_tree@KU\?\$pair@\$\$CBKJ@std@@' && echo "D $1"; rm -f $o
