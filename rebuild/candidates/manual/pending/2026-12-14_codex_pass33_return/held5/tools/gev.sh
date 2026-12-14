#!/bin/bash
# gev.sh <payload dir> <work dir> [strict|ns] : grade in the eventunit sandbox root (root_ev) with its header overlay + the replayed pass 33 headers
source $S/wine/env.sh >/dev/null 2>&1; cd $S/held5/root_ev
export FABLE_ROOT=$S/held5/root_ev FABLE_HDR_OVERLAY=$S/held5/root_ev/rebuild/ovinc:$S/v33/include LANDVERIFY_WORK=$2
if [ "${3:-strict}" = strict ]; then export LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1; else unset LANDVERIFY_STRICT_HEADERS LANDVERIFY_STRICT_LEAF; fi
timeout 3400 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py $1/payload.json $1/oracle.tsv --recheck-landed > $1/grade.log 2>&1 </dev/null
