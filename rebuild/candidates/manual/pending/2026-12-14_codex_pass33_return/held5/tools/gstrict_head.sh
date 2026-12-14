#!/bin/bash
# gstrict_head.sh <payload dir> <work dir> : HEAD text in the real repo under strict headers + strict leaf (which header verdict does HEAD's own text get)
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; unset FABLE_HDR_OVERLAY FABLE_ROOT; export LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_WORK=$2
timeout 3000 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py $1/payload.json $1/oracle.tsv --recheck-landed > $1/grade.log 2>&1 </dev/null
