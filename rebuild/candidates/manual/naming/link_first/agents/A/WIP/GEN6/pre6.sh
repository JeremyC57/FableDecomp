#!/bin/bash
# pre6.sh KIT: pre-check, kit_tests and new-self scan of a built kit in $W
K=$1; D=$KITS/$K; O=$L/pre/$K; cd $W; CO=tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator
git checkout -q -- rebuild; [ -n "$GP" ] && { git checkout -q -- tools; git apply $GP || exit 1; }; git clean -nd rebuild | head -3; rm -rf $O; mkdir -p $O $D/logs
P=rebuild/candidates/manual/pending/2026-12-23_gen/$K; rm -rf $P; mkdir -p $P; cp -r $D/. $P/   # the gate wants the kit inside the repository
LAND_PRE=1 bash $S/gate_slot.sh bash $P/land_check.sh $O > $D/logs/precheck.log 2>&1; tail -4 $D/logs/precheck.log | cut -c1-600
git checkout -q -- rebuild ghidra_out; rm -rf $W/rebuild/candidates/manual/pending/2026-12-23_gen; git status --porcelain | head -3
nice -n 5 python3 $CO/kit_tests.py $K > $D/logs/kit_tests.log 2>&1; tail -3 $D/logs/kit_tests.log | cut -c1-400
echo PRE6_END
