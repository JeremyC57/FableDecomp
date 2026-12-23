#!/bin/bash
# mkhh.sh KDIR : HEAD's object of every row of A.txt into KDIR/hh (HEAD text from origin/FullDecomp, compiled in hw)
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; mkdir -p $K/hh $K/hd; for a in $(cat $K/A.txt); do [ -s $K/hh/$a.obj ] && continue; f=$(cd $W; ls rebuild/src/compiled/*/*/*_$a.cpp); git -C $W show origin/FullDecomp:$f > $K/hd/$a.head.cpp; python3 $B/tools2/catflag.py $a $K/hd/$a.head.cpp; bash $B/tools2/try_hw.sh $K/hd $a $K/hd/$a.head.cpp | head -1 | grep -v MATCH; cp $K/hd/g/$a/$a.obj $K/hh/; done
