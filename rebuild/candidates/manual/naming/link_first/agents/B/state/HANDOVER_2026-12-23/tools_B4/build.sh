#!/bin/bash
# build.sh KDIR KITNAME ROWS.txt : prep + build in w2, under orphan.lock
source LANEROOT/p9_b4.env; export W=${BT:-$S/p9_b4/w2}; export FABLE_ROOT=$W; cd $W; K=$1; N=$2; R=$3
git checkout -q -- rebuild; python3 $S/p9_b4/tools/apply.py $R; [ -f $K/edit.py ] && python3 $K/edit.py; git diff > $K/edits.patch; git checkout -q -- rebuild
[ -f $K/RB ] && RB=$(cat $K/RB); [ -f $K/OFFSETS.tsv ] && export B4_OFFSETS=$K/OFFSETS.tsv
CC="--cache $S/p9_b4/census/cache"; rm -rf $K/out; python3 $RB prep $K/KIT.tsv $K/out $CC 2>&1 | tail -2; git apply $K/edits.patch
python3 $S/p9_b4/tools/anonself.py $K/out $K/HAND.tsv
[ -f $K/pre.py ] && python3 $K/pre.py; flock LANEROOT/orphan2.lock nice -n 10 python3 $RB build $K/KIT.tsv $K/out --kit-id $N $CC --hand $K/HAND.tsv $([ -f $K/HEADERS ] && echo --headers) $([ -f $K/PKD.tsv ] && echo --pk-debt $K/PKD.tsv) $([ -d $K/harm ] && echo --harmless $K/harm) > $K/build.log 2>&1; tail -14 $K/build.log | cut -c1-500; cut -c1-500 $K/out/LEFT.tsv; git status --short | wc -l; echo RUN_DONE $N
