#!/usr/bin/env bash
# census569.sh <tag> <addr...>: HEAD compiles (recheck.py payload, vland --recheck-landed) of landed census rows into work/cen_<tag>
# (from work/rsroot, FABLE_ROOT=rsroot), objects kept for llvm-nm. No locks (coordinator 2026-11-28: census compiles take none).
set -u
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
: ${S:?}; W=$S/w22/agentNF569; t=$1; shift
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
mkdir -p $W/work/cenp_$t; python3 $LT/recheck.py $W/work/cenp_$t "$@" > $W/work/cenp_$t.log 2>&1
timeout 900 env LANDVERIFY_WORK=$W/work/cen_$t python3 -u $LT/vland.py $W/work/cenp_$t/payload.json $W/work/cenp_$t/oracle.tsv --recheck-landed > $W/work/cen_$t.log 2>&1
echo CENSUS_DONE $t
