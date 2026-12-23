#!/bin/bash
# gradeall.sh KDIR : compile p/ into no/ and HEAD into hh/, grades into KDIR/grades.txt
B=LANEROOT/p9_b7; cd $B; k=$1; source env2; : > $k/grades.txt
for a in $(cat $k/A.txt); do bash tools2/try_hw.sh $B/$k $a $B/$k/p/$a.cpp | head -1 >> $k/grades.txt; cp $k/g/$a/$a.obj $k/no/; HW=$W/ bash k30x/one.sh $a $B/$k/hh; done > /dev/null 2>&1
echo GRADED >> $k/grades.txt
