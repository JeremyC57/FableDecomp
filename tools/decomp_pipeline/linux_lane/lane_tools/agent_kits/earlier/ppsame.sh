#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# ppsame.sh <header rel> <macro...>: compare original vs overlay preprocessed with -DFABLE_RETAIL_DEF_CLASS_BASE and the given macros (assert names normalised)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; A=$S/w23/agentDEF32; W=$S/w23/wt_DEF32; cd $W
h=$1; shift; D="-DFABLE_RETAIL_DEF_CLASS_BASE"; for m in "$@"; do D="$D -D$m"; done
pp(){ cpp -P -nostdinc -undef -D_MSC_VER=1310 -D_M_IX86=600 -D_WIN32 $D -I rebuild/include -I $A/stubinc $1 2>/dev/null | grep -v '^\s*$' | sed -E 's/fable_static_assert_[0-9]+/SA/g'; }
a=$(pp rebuild/include/$h); b=$(pp $A/HEADERS/$h)
[ "$a" == "$b" ] && echo "IDENTICAL $(echo "$a" | wc -l) lines: $h with DEF_CLASS_BASE $*" || { echo "DIFF $h $*"; diff <(echo "$a") <(echo "$b") | head; }
