#!/bin/bash
# lk.sh ADDR: the row's test linked with its draft object, every unresolved name once
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/tb; a=$1; mkdir -p $D/tw3/$a; cp $D/test/$a.cpp $D/tw3/$a/X_${a}_test.cpp; cd $S/wt_cb4_t
PASSTEXT="$2" ROWOBJ=$D/obj/$a.obj FABLE_ROOT=$PWD FABLE_REPO=$PWD python3 $L/t/onetest2.py $D/tw3/$a/w $D/tt2/rebuild/include $D/tw3/$a/X_${a}_test.cpp > $D/tw3/$a.out 2>&1; grep "unresolved" $D/tw3/$a.out | sed 's/.*(\(?.*\)) ref.*/\1/' | cut -c1-200 | sort -u; grep -v unresolved $D/tw3/$a.out | tail -4 | cut -c1-240
