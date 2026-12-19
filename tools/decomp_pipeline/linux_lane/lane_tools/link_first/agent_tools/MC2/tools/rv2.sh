#!/bin/bash
# rv2.sh NAME PYCODE : apply python replacement code to src3/007a4660.cpp into we/var_NAME.cpp and report
n=$1; code=$2
python3 -c "
s=open('$FABLE_P5_WORK/src3/007a4660.cpp').read()
s0=s
$code
assert s!=s0, 'no change'
open('$FABLE_P5_WORK/we/var_$n.cpp','w').write(s)" || exit 1
python3 $FABLE_P5_WORK/tools/q2.py 007a4660 $FABLE_P5_WORK/we/var_$n.cpp '?FrameUpdate@CTCWillEnflame@@UAEXXZ' --len 2284 > $FABLE_P5_WORK/we/var_$n.out 2>&1
echo "$n $(head -1 $FABLE_P5_WORK/we/var_$n.out|cut -d' ' -f2) $(python3 $FABLE_P5_WORK/tools/skel.py $FABLE_P5_WORK/we/var_$n.out) $(python3 $FABLE_P5_WORK/tools/fulld.py $FABLE_P5_WORK/we/var_$n.out)"
