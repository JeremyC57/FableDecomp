#!/bin/bash
# scr.sh SELF BINDER SPELLING : make candidate, grade with self's // Flags, pa vs binder
source $S/p9_b2.env; T=$S/p9_b2/tools; a=$1; b=$2; sp=$3
fl() { grep -m1 '^// Flags:' $1 | sed 's#// Flags:##; s/none//' | tr ' ' '\n' | grep '^/' | tr '\n' ' '; }
sf=$(ls $W/rebuild/src/compiled/00/${a:2:2}/*_$a.cpp | head -1); bf=$(ls $W/rebuild/src/compiled/00/${b:2:2}/*_$b.cpp | head -1)
c=$S/p9_b2/scr/s_$a.cpp; python3 $T/mkinst.py $bf "$sp" $c > /dev/null
g=$(bash $T/try.sh $c $a $(fl $sf) | head -1); so=$S/p9_b2/try/s_${a}_$a/$a.obj
bo=$S/p9_b2/try/$(basename $bf .cpp)_$b/$b.obj; [ -f $bo ] || bash $T/try.sh $bf $b $(fl $bf) > /dev/null
p=$( [ -f $so ] && bash $T/pa.sh $so $bo | tail -1); echo -e "$a\t$b\t[$(fl $sf)|$(fl $bf)]\t$g\t$p"
