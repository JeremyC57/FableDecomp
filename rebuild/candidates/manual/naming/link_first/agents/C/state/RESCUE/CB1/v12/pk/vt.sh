#!/bin/bash
# vt.sh ADDR...: vtgate2 of obj/ADDR.obj with the kit's names in the bindings
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk; cd $W/tools/decomp_pipeline/linux_lane/lane_tools
for a in "$@"; do W=$D/vtree VTG_HEAD_BINDINGS=$D/rb.tsv nice -n 19 python3 $PWD/coordinator/vtgate2.py $D/obj/$a.obj > $D/obj/$a.vt 2>&1; echo "$a $(tail -1 $D/obj/$a.vt)"; grep "BAD \|LONGER\|RTTI_SL\|not found\|rror" $D/obj/$a.vt | cut -c1-230 | sed 's/^/    /'; done
