#!/bin/bash
# droprow.sh KDIR ADDR.. : takes rows out of a kit folder (p/ -> dropped/), HEAD text back into the trial tree, lists regenerated
B=LANEROOT/p9_b7; cd $B; source env2; k=$1; shift; mkdir -p $k/dropped
for a in $*; do mv $k/p/$a*.cpp $k/dropped/; rm -f $k/no/$a.obj $k/hh/$a.obj; sed -i "s/\b$a\b//" $k/A.txt; grep "^$a" $k/HAND.tsv >> $k/dropped/HAND_out.tsv; f=$(cd $W; ls rebuild/src/compiled/*/*/*_$a.cpp); git -C $W show HEAD:$f > hw/$f; [ -f $k/flags.tsv ] && sed -i "/^$a/d" $k/flags.tsv; done; python3 tools2/kitgen.py $k | tail -1
