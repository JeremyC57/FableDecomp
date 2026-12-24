#!/bin/bash
# try.sh NAME CMPDIR : fnsame of all rows of $L/NAME_all.txt with $L/NAME_ren.txt, then chk.sh; result CMPDIR/fn.txt, CMPDIR/chk.txt
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/n.sh; cd $L/t; N=$1; D=$2; mkdir -p $D
X=$(for a in $(cat $L/${N}_all.txt); do n=$(grep "^$a=" $L/${N}_ren.txt | cut -d= -f2-); echo "$a${n:+=$n}"; done)
python3 $L/tools/fnsame.py $D $X > $D/fn.txt 2>&1; bash $L/tools/chk.sh $D $L/${N}_all.txt $L/${N}_ren.txt > $D/chk.txt 2>&1
