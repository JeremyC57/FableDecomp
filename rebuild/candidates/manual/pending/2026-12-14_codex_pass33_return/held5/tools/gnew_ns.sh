#!/bin/bash
# gnew_ns.sh <payload dir> <work dir> : as gnew.sh but default (non-strict) policy, for landed callers compared against their HEAD grade
source $S/wine/env.sh >/dev/null 2>&1; cd $S/held5/root
unset LANDVERIFY_STRICT_HEADERS LANDVERIFY_STRICT_LEAF; export FABLE_ROOT=$S/held5/root FABLE_HDR_OVERLAY=$S/held5/root/rebuild/ovinc:$S/v33/include LANDVERIFY_WORK=$2
timeout 3000 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py $1/payload.json $1/oracle.tsv --recheck-landed > $1/grade.log 2>&1 </dev/null
