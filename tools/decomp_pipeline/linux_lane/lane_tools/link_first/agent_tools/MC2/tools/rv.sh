#!/bin/bash
# rv.sh NAME PYEXPR : apply python replacement code to src3/007a56b0.cpp into var_NAME.cpp and report
n=$1; code=$2
python3 -c "
s=open('$FABLE_P5_WORK/src3/007a56b0.cpp').read()
$code
open('$FABLE_P5_WORK/var_$n.cpp','w').write(s)"
python3 $FABLE_P5_WORK/tools/q2.py 007a56b0 $FABLE_P5_WORK/var_$n.cpp '?FrameUpdate@CTCForcePushPower@@UAEXXZ' --len 1998 > $FABLE_P5_WORK/var_$n.out 2>&1
echo "$n $(head -1 $FABLE_P5_WORK/var_$n.out|cut -d' ' -f2) $(python3 $FABLE_P5_WORK/tools/skel.py $FABLE_P5_WORK/var_$n.out) regs: $(sed -n 6,9p $FABLE_P5_WORK/var_$n.out | tr '\n' '|')"
