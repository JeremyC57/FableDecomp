#!/bin/bash
# probe.sh ADDR CLASS : compile row ADDR, list its ??_G/??_7/??1/??0 of CLASS
D=/tmp/claude-0/s/998039617953/scratchpad/p4c/ncm; cd $D; a=$1; c=$2
[ -f $D/o/h_$a.obj ] || ./cc.sh $a $D/o/h_$a.obj >/dev/null
[ -f $D/o/h_$a.obj ] || { echo "$a COMPILE_FAIL"; exit 1; }
echo "$a: $(python3 defs.py $D/o/h_$a.obj | grep -E "^\?\?(_G|_7|1|0|_E)$c@" | tr '\n' ' ')"
