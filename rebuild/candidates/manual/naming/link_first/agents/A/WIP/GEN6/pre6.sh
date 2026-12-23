#!/bin/bash
# pre6.sh KIT: pre-check, kit_tests and new-self scan of a built kit in $W
K=$1; D=$KITS/$K; CL="$L/unnew.sh $KEEP/GEN_OPEN_1/edits.patch $KEEP/GEN_SDK_3/edits.patch $S/keep/MAIN/gate_patches_3.patch"; O=$L/pre/$K; cd $W; CO=tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator
$CL; [ -n "$GP" ] && { git checkout -q -- tools; git apply $GP || exit 1; }; rm -rf $O; mkdir -p $O $D/logs
P=rebuild/candidates/manual/pending/2026-12-23_gen/$K; rm -rf $P; mkdir -p $P; cp -r $D/. $P/   # the gate wants the kit inside the repository
LAND_PRE=1 bash $S/gate_slot.sh bash $P/land_check.sh $O > $D/logs/precheck.log 2>&1; tail -4 $D/logs/precheck.log | cut -c1-600
git checkout -q -- ghidra_out rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1; KEEPTOOLS=1 $L/unnew.sh $KEEP/GEN_OPEN_1/edits.patch $KEEP/GEN_SDK_3/edits.patch; rm -rf $W/rebuild/candidates/manual/pending/2026-12-23_gen; git status --porcelain | head -3
nice -n 5 python3 $CO/kit_tests.py $K > $D/logs/kit_tests.log 2>&1; tail -3 $D/logs/kit_tests.log | cut -c1-400
[ -n "$GP" ] || git checkout -q -- tools
timeout 1500 $L/chk6.sh $K > $D/logs/chk6.log 2>&1; grep -v "NOADDR.*\sn\s" $D/logs/chk6.log | cut -c1-260
bash $L/scrub.sh $K; echo PRE6_END
