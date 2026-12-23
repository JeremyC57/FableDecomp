#!/bin/bash
# full2.sh KDIR KIT : the steps of full.sh after vtpre (kitfin, moves, rmoves, after)
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; N=$2; cd $W
python3 $B/tools2/kitfin.py $K $N > $K/kitfin.out 2>&1; tail -1 $K/kitfin.out; bash $B/tools2/moves.sh $FABLE_KITS_OUT/$N > $K/moves.out 2>&1; m=$(grep misses $B/_mv/apply.log | head -1); echo "$m"; [ -s $FABLE_KITS_OUT/$N/TABLE_CHANGES.tsv ] && ! echo "$m" | grep -q "misses 0" && { echo FULL_STOP moves; exit 1; }
sed -n '/^address	from/,$p' $K/moves.out > $K/MOVES.tsv; [ ! -s $K/moves_fix.sed ] || sed -i -f $K/moves_fix.sed $K/MOVES.tsv; cat $K/MOVES.tsv; python3 $B/tools2/rmoves.py $K || { echo FULL_STOP rmoves; exit 1; }; python3 $B/tools2/kitfin.py $K $N 2>&1 | tail -1
bash $B/tools2/after.sh $K $N
