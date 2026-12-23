#!/bin/bash
# pc.sh KIT: the pre-check alone (after a change of comments or tables of a kit whose objects were checked by pre6.sh)
K=$1; D=$KITS/$K; O=$L/pre/$K; cd $W; CL="$L/unnew.sh $KEEP/GEN_OPEN_1/edits.patch $KEEP/GEN_SDK_3/edits.patch"; $CL; rm -rf $O; mkdir -p $O
P=rebuild/candidates/manual/pending/2026-12-23_gen/$K; rm -rf $P; mkdir -p $P; cp -r $D/. $P/
LAND_PRE=1 bash $S/gate_slot.sh bash $P/land_check.sh $O > $D/logs/precheck.log 2>&1; tail -4 $D/logs/precheck.log | cut -c1-600
git checkout -q -- ghidra_out rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1; $CL; rm -rf $W/rebuild/candidates/manual/pending/2026-12-23_gen; git status --porcelain | head -3; bash $L/scrub.sh $K
