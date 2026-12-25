#!/bin/bash
# tr.sh NAME...: compile try/NAME.cpp with 30 s limit
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; M=$L/v12/sm; H=$(ls -d $L/v12/kt/head_*); cd $H
for n in "$@"; do S0=$(date +%s%N); FABLE_ROOT=$H FABLE_REPO=$H nice -n 19 timeout 30 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $M/try/$n.cpp $M/try/$n.obj -I$M/inc -I$H/rebuild/include > $M/try/$n.out 2>&1; echo "$n $(( ($(date +%s%N)-S0)/1000000 ))ms $(head -c 300 $M/try/$n.out)"; for p in $(pgrep -f "cl.exe.*v12.sm.try.$n"); do kill $p; done; done
