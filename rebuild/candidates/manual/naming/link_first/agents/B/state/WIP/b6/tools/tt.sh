#!/bin/bash
# tt.sh ADDR [leaf substr]: t.sh; on SRC_FAIL compiler errors; on DIFFER dif.py
source /opt/fable_lane/p9_b6.env; a=$1; cd $S/p9_b6/e; R=$(bash ../tools/t.sh $a); echo "$R" | grep -v ^obj
echo "$R" | grep -q SRC_FAIL && bash ../tools/cc.sh $a.cpp
echo "$R" | grep -q DIFFER && python3 ../tools/dif.py ../try/${a}_$a/$a.obj $a "$2" | head -${N:-70}
true
