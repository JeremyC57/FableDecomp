#!/bin/bash
# preamble.sh <Class> <retail-macro>: landed rows that include engine/<Class>.h and define <retail-macro>; print their #define lines (first 3 rows)
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_BEH66
cd $W/rebuild/src
fs=$(grep -rl "#define $2\b" . | xargs grep -l "engine/$1.h" 2>/dev/null | head -${3:-3})
for f in $fs; do echo "## $f ($(grep -c . $f) lines)"; grep -E '^#(define|undef|include|pragma)' $f | head -40; done
