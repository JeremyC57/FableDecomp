#!/bin/bash
# post.sh KDIR KIT : the steps of full.sh after a complete build whose count check stopped it
source LANEROOT/p9_b7/env2; B=$S/p9_b7; K=$1; N=$2; cd $W
[ ! -s $K/VT_ACCEPT.tsv ] || cp $K/VT_ACCEPT.tsv $K/out/VT_ACCEPT.tsv
[ ! -s $K/postbuild.py ] || python3 $K/postbuild.py
bash $B/tools2/vtpre.sh $K || { echo FULL_STOP vtpre; exit 1; }
python3 $B/tools2/kitfin.py $K $N > $K/kitfin.out 2>&1; tail -1 $K/kitfin.out; bash $B/tools2/moves.sh $FABLE_KITS_OUT/$N > $K/moves.out 2>&1; m=$(grep misses $B/_mv/apply.log | head -1); echo "$m"; [ -s $FABLE_KITS_OUT/$N/TABLE_CHANGES.tsv ] && ! echo "$m" | grep -q "misses 0" && { echo FULL_STOP moves; exit 1; }
sed -n '/^address	from/,$p' $K/moves.out > $K/MOVES.tsv; [ ! -s $K/moves_fix.sed ] || sed -i -f $K/moves_fix.sed $K/MOVES.tsv; cat $K/MOVES.tsv; python3 $B/tools2/rmoves.py $K || { echo FULL_STOP rmoves; exit 1; }; python3 $B/tools2/kitfin.py $K $N 2>&1 | tail -1
bash $B/tools2/after.sh $K $N
