#!/bin/bash
# ctpre.sh KDIR KIT : gate step 4c (calltargets.py) on the builder's new objects, before the gate
source /opt/fable_lane/p9_b6/env2; K=$1; N=$2; T=$K/ct; rm -rf $T; mkdir -p $T
for f in $K/out/_work/obj/*.new.obj; do a=$(basename $f .new.obj); cp $f $T/$a.obj; done
c=$W/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/calltargets.py
[ -f $c ] || { c=$S/p9_b6/try/calltargets.py; git -C $S/wt_b6 show origin/FullDecomp:tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/calltargets.py > $c; }
E=${FABLE_EXE:-$(ls $S/dl/Fable.exe $S/Fable.exe 2>/dev/null | head -1)}
python3 -I $c $FABLE_KITS_OUT/$N $T --root $W --exe "$E" > $K/ct.out 2>&1; rc=$?; grep '^BAD' $K/ct.out | cut -c1-300; tail -1 $K/ct.out; exit $rc
