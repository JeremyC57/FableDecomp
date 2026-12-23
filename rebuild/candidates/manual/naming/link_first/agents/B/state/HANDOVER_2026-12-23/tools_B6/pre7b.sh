#!/bin/bash
# pre7b.sh kNN KIT_FOLDER : sr/precheck_7b.py (strong clashes between the kit's own objects, as gate step 7b) on the objects of the last build
cd LANEROOT/p9_b6; K=$1; F=$(realpath $2); D=$K/pf7b; rm -rf $D; mkdir -p $D/lv $D/own_head
for a in $(cat $F/rows.txt); do O=$K/out/_work/obj; [ -f $O/$a.new.obj ] || { echo "no object $a"; continue; }; L=$D/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $L; ln $O/$a.new.obj $L/$a.obj 2>/dev/null || cp $O/$a.new.obj $L/$a.obj; ln $O/$a.head.obj $D/own_head/$a.obj 2>/dev/null || cp $O/$a.head.obj $D/own_head/$a.obj; done
python3 ../sr/precheck_7b.py $D $F; r=$?; rm -rf $D; echo "PRE7B rc=$r"; exit $r
