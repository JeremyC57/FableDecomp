#!/bin/bash
# hand.sh LST: HAND lines (HEAD object v. new object), all read from the kt head export
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; H=$(ls -d $L/v12/one03/kt/head_*); D=$L/v12/one03; T=$D/nt; mkdir -p $D/obj_old $T/rebuild; ln -sfn $H/rebuild/oracles $T/rebuild/oracles; cd $H
for a in $(cat $1); do f=$(ls rebuild/src/compiled/*/*/*_$a.cpp); mkdir -p $T/$(dirname $f); cp $D/src/$a.cpp $T/$f; done
ln -sfn $H/tools $T/tools; ln -sfn $H/ghidra_out $T/ghidra_out; export LT=$H/tools/decomp_pipeline/linux_lane/lane_tools; OLDTREE=$H W=$T PYTHONPATH=$L/t python3 $L/v12/autohand2.py $D/obj_old $D/obj $(cat $1)
