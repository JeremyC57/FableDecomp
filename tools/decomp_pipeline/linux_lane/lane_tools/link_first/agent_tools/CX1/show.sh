#!/bin/bash
# show.sh ADDR [n] : tip source of a landed row (path, then first n lines, long lines cut)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh
f=$(git -C $W ls-tree -r --name-only origin/FullDecomp rebuild/src/compiled/${1:0:2}/${1:2:2}/ | grep "_$1.cpp$" | head -1)
echo "## $f"; git -C $W show origin/FullDecomp:$f | cut -c1-${3:-200} | head -${2:-50}
