#!/bin/bash
# pretest.sh KIT...: the lane's kit_tests.py on a kit folder made from the patch (private S root), one kit at a time
H=$L/headtree; export S=$L/sroot W=$H FABLE_ROOT=$H FABLE_REPO=$H
for k in "$@"; do set -- $k; nice -n 10 python3 $H/tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/kit_tests.py $k > $L/pretest_$k.log 2>&1; echo "$k exit $?"; tail -2 $L/pretest_$k.log | cut -c1-200; done
