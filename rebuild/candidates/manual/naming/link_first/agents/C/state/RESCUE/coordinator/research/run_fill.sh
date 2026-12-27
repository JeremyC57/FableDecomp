#!/bin/bash
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh; export FABLE_ROOT=$S/wt_coord S; cd $FABLE_ROOT
python3 $S/research/fill_orphan.py verify 400 || { echo "NOT FILLED"; exit 1; }
for w in 0 1; do python3 $S/research/fill_orphan.py fill $w 2 CCountedPointer > $S/research/fill_$w.log 2>&1 & done; wait; tail -n2 $S/research/fill_?.log; ls $S/orphan_cache | wc -l
