#!/bin/bash
# lay16.sh: the lane 1 files of C_ONE_16 on the present head, after C_ONE_11 has landed. Only headers that differ from the head stay in the input. lk.sh (background) ends LKEND.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB1; N1=$S/swarm/names1; I=$N1/p11/in/C_ONE_16; K=C_ONE_16; W=$S/wt_coord; D=$L/v12/one16
git -C $W merge-base --is-ancestor HEAD HEAD; grep -q "CLOSEST_BY_INDEX_OR_POS_ONE" $W/rebuild/include/engine/CPSCSplineBase.h && [ -f $W/rebuild/include/engine/CLandscapeBackgroundLoadTask.h ] || { echo "C_ONE_11 is not in wt_coord"; exit 1; }
: > $N1/k16/H; while IFS=$'\t' read n p; do if [ -f $W/$p ] && cmp -s $W/$p $I/hdr/$n; then echo "as at the head: $p"; else printf "%s\t%s\n" $n $p >> $N1/k16/H; fi; done < $N1/k16/HDRPATH.full.tsv; cp $N1/k16/H $I/HDRPATH.tsv; echo "own headers:"; cut -f2 $I/HDRPATH.tsv
[ "$(wc -l < $I/HDRPATH.tsv)" = 6 ] || { echo "not six headers"; exit 1; }
o=$(git -C $W diff --name-only 355139f4fb HEAD | grep -E "$(paste -sd'|' $N1/p11/t/o16all.rows)|$(cut -f1 $I/HDRPATH.tsv | paste -sd'|')"); echo "kit files that moved since 355139f4fb: ${o:-none}"
# the base of every file: row sources, tests and headers of the kit must not have moved since BASE.tsv
sed '/^(setsid nohup/d' $N1/lanekit.sh > $N1/k16/lanekit16.sh; ln -sfn $I $N1/in/$K
cd $N1; bash $N1/k16/lanekit16.sh 16; HD=$(git -C $W rev-parse HEAD)
for f in comp.sh chk.sh envr.sh pack.sh pt.sh t/pretrial.sh; do sed "s#one11#one16#g; s#C_ONE_11#$K#g; s#a1bb2df79495c0ecc0e7ce4471fc14c6f6467998#$HD#g" $L/v12/one11/$f > $D/$f; done
mkdir -p $D/flags; : > $D/flags/00a92740   # the row loses its two extra flags
echo "$D/inc engine/CVertexStreamConverter.h" > $L/k/$K/newhdr.txt; cp $N1/k16/USED_OK.txt $L/k/$K/; cp $N1/k16/DIFFCOPY_OK.txt $L/k/$K/kitfiles/
for f in packh.sh repack.sh; do sed "s#one11#one16#g; s#C_ONE_11#$K#g" $S/swarm/kitwork/C_ONE_11/$f > $S/swarm/kitwork/$K/$f; done
grep -ln "one11\|C_ONE_11\|one03\|C_ONE_03" $D/*.sh $D/*.py $D/t/* $L/k/$K/* $S/swarm/kitwork/$K/*.sh
echo "LAID $(wc -l < $D/all.lst) rows, model rows $(wc -l < $D/model.rows)"
