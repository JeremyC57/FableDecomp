#!/bin/bash
# gbase.sh <payload dir> <work dir> : HEAD grade in the real repo, no overlay, default (non-strict) policy
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; unset FABLE_HDR_OVERLAY LANDVERIFY_STRICT_HEADERS LANDVERIFY_STRICT_LEAF FABLE_ROOT; export LANDVERIFY_WORK=$2
timeout 3000 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py $1/payload.json $1/oracle.tsv --recheck-landed > $1/grade.log 2>&1 </dev/null
