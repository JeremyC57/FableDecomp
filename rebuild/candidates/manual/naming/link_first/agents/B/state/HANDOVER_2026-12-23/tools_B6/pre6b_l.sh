#!/bin/bash
# pre6b.sh ENVFILE KDIR KITNAME : gate step 6b's two checks (strongdef_check.py, which runs orphan_check.py --symbols) on their own, unmodified, with the build's objects.
# The tree of ENVFILE must hold the kit's edits (as after a build).
source $1; K=$2; KIT=$FABLE_KITS_OUT/$3; L=$K/pre6b; cd $W || exit 1; rm -rf $L; mkdir -p $L/own_head
rows=$(tail -n +2 $KIT/OWNERS.tsv | cut -f1 | sort -u)
for a in $rows; do d=$L/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; cp $K/out/_work/obj/$a.new.obj $d/$a.obj || exit 2; cp $K/out/_work/obj/$a.head.obj $L/own_head/$a.obj || exit 2; done
GATE_JOBS=2 nice -n 5 flock LANEROOT/strong6b.lock python3 $LT/coordinator/kit/strongdef_check.py $KIT $L $rows > $L/result.txt 2>&1; echo "rc=$?" >> $L/result.txt; tail -12 $L/result.txt | cut -c1-400
