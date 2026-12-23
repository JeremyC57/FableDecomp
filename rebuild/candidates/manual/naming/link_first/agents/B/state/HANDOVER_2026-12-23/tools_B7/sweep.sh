#!/bin/bash
# sweep.sh SRC SYMPART N... : size, relocation count and code hash of the function at each /d2inlT N (0 = default budget)
source LANEROOT/p9_b7/env2; cd $W; s=$1; y=$2; shift 2; o=$(mktemp -d LANEROOT/p9_b7/k33x/v/sw.XXXX)
for t in "$@"; do f=/d2inlT$t; [ $t = 0 ] && f=; timeout 60 nice -n 10 python3 -I $LT/c32x/fx/cc.py $s $o/t.obj $f >/dev/null 2>&1; echo "T$t $(python3 $S/p9_b7/tools2/dt2.py $o/t.obj "$y")"; done; rm -r $o
