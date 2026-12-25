#!/bin/bash
# hand.sh LST: HAND lines (old object v. new object) for the rows of LST -> stdout; the HEAD objects go to obj_old
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/u4; T=$D/nt; mkdir -p $D/obj_old $T/rebuild; ln -sfn $W/rebuild/oracles $T/rebuild/oracles; cd $W
for a in $(cat $1); do f=$(git ls-files "rebuild/src/compiled/*$a.cpp"); mkdir -p $T/$(dirname $f); cp $D/src/$a.cpp $T/$f; fl=$(awk -F'\t' -v a=$a '$1==a{print $4}' $D/rows.tsv | sed 's/none//')
 [ -f $D/obj_old/$a.obj ] || nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $D/obj_old/$a.obj $fl > /dev/null 2>&1; done
OLDTREE=$W W=$T PYTHONPATH=$L/t python3 $L/v12/autohand.py $D/obj_old $D/obj $(cat $1)
