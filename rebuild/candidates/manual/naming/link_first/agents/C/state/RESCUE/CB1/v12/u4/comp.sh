#!/bin/bash
# comp.sh ADDR...: compiles src/ADDR.cpp with the overlay headers; obj/ADDR.obj
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
D=$L/v12/u4; mkdir -p $D/obj; cd $W
for a in "$@"; do
 fl=$(awk -F'\t' -v a=$a '$1==a{print $4}' $D/rows.tsv | sed 's/none//'); rm -f $D/obj/$a.obj
 nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $D/src/$a.cpp $D/obj/$a.obj -I$D/inc $fl > $D/obj/$a.log 2>&1
 [ -f $D/obj/$a.obj ] && echo "$a ok" || { echo "$a FAIL"; grep -i error $D/obj/$a.log | head -4; }
done
