#!/bin/bash
# ppgrep.sh <file>: print the file if its clang -E text names map<unsigned long,long> or its _Rb_tree
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_DEF50
clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I $W/rebuild/include $1 2>/dev/null | grep -v "fable_static_assert\|FABLE_STATIC_ASSERT" | tr -s ' \t' ' ' | grep -qE "map ?< ?(unsigned long|DWORD|ulong|uint32_t|unsigned int) ?, ?(long|LONG|int32_t) ?[,>]|_Rb_tree ?< ?unsigned long ?, ?(std::)?pair ?< ?(const unsigned long|unsigned long const) ?, ?long ?>" && echo $1
