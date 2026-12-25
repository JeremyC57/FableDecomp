#!/bin/bash
# prekit1.sh KIT LST: CB2's prekit.sh on k/KIT/HAND.tsv (self lines that change) and the rows of LST
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; F=$L/pk_$N; mkdir -p $F; cp $2 $F/in.txt; awk -F'\t' 'NR>1&&$1==$4&&$2!=$3{print $1"\t"$2"\t"$3}' $L/k/$N/HAND.tsv > $F/HAND0.tsv; bash $S/lanes/CB2/r/prekit.sh $F
