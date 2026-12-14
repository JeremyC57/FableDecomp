#!/bin/bash
# gnew.sh <payload dir> <work dir> : grade the sandbox-root payload with the staged sources + the replayed pass 33 headers, strict headers + strict leaf
source $S/wine/env.sh >/dev/null 2>&1; cd $S/held5/root
export FABLE_ROOT=$S/held5/root FABLE_HDR_OVERLAY=$S/held5/root/rebuild/ovinc:$S/v33/include LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$2
timeout 3000 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py $1/payload.json $1/oracle.tsv --recheck-landed > $1/grade.log 2>&1 </dev/null
