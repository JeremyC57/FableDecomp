#!/bin/bash
# runp.sh ADDR... : grade p/ADDR.cpp with p9_lf21 try.sh; one line per row to p/grades.txt
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/p9_lf22
for a in "$@"; do TRY_TIMEOUT=400 bash $S/p9_lf21/tools/try.sh p/$a.cpp $a > p/$a.try 2>&1; echo "$a $(head -1 p/$a.try | cut -c1-200)" >> p/grades.txt; done
echo RUNP_DONE "$@" >> p/grades.txt
