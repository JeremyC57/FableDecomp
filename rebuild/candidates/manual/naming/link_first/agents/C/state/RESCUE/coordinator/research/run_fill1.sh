#!/bin/bash
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh; export FABLE_ROOT=$S/wt_coord S; cd $FABLE_ROOT
python3 $S/research/fill_orphan.py fill 0 1 @$S/research/left_cb1.txt > $S/research/fill_cb1.log 2>&1; tail -n1 $S/research/fill_cb1.log
python3 $S/research/fill_orphan.py fill 1 2 CCountedPointer > $S/research/fill_1b.log 2>&1; tail -n1 $S/research/fill_1b.log
