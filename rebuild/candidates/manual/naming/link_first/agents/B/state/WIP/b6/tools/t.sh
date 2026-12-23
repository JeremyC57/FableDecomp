#!/bin/bash
# t.sh ADDR [SRC] : try e/ADDR.cpp; prints grade, NEQ lines, SELF; if the first line has no Leaf the row's old Leaf is used
source /opt/fable_lane/p9_b6.env; a=$1; s=${2:-$S/p9_b6/e/$a.cpp}
bash $S/p9_b6/tools/try.sh $s $a; o=$S/p9_b6/try/$(basename $s .cpp)_$a/out
grep -E '^  (NEQ|SELF)' $o | cut -c1-220; grep -q '^grade' $o || head -20 $o
