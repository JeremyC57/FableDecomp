#!/bin/bash
# part.sh: the rows of $S/warm/todo.txt first, then the full build again
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
export LP=$L/lp1 FABLE_ROOT=$L/root CENSUS; unset BUILD_ORDER
python3 $T/probe/build_objs.py 6 $S/warm/todo.txt; rc=$?
date -u; echo "part rc $rc"; [ $rc = 0 ] || { echo "part.sh FAILED"; exit 1; }
echo done > $S/warm/todo.done; echo "part.sh done"
exec bash $L/snapn.sh 2 >> $L/snap2.log 2>&1
