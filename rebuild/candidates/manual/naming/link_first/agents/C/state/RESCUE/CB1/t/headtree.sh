#!/bin/bash
# headtree.sh: v12/kt/head_<commit> of ${BASEREF:-origin/FullDecomp-C}, in place of the older one (the first half of ktree.sh, for use before mkkit.sh)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; T=$L/v12/kt; [ -d "$T" ] || exit 1; cd $W; H=$(git rev-parse --short=10 ${BASEREF:-origin/FullDecomp-C}) || exit 1; [ -d "$T/head_$H" ] && { echo "$T/head_$H is there"; exit 0; }
pgrep -f "CB1/t/ktrial.py" >/dev/null && { echo "a trial uses the old tree"; exit 1; }
mkdir -p $T/new_$H && git archive ${BASEREF:-origin/FullDecomp-C} ghidra_out/coverage.tsv tools rebuild/oracles rebuild/src rebuild/include rebuild/build_candidates.ps1 | tar -x -C $T/new_$H || exit 1
for o in $T/head_*; do [ -d "$o" ] && mv "$o" $T/old_tree; done; mv $T/new_$H $T/head_$H; rm -r $T/old_tree; ls -d $T/head_*
