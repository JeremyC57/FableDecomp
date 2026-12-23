#!/bin/bash
# rowdata.sh KIT.. : A's gate step 4d on my own objects (KDIR/no) before a build
B=LANEROOT/p9_b7; for k in "$@"; do mkdir -p $B/rd/w/$k; ls $B/$k/p/*.cpp | grep -v _test | sed 's/.*\///;s/\.cpp//' > $B/rd/w/$k/rows.txt; (cd $B/wt2; python3 -I $B/rd/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/rowdata.py $B/rd/w/$k $B/$k/no --exe /opt/fable_retail/Fable.exe | cut -c1-220 | tail -12); done
