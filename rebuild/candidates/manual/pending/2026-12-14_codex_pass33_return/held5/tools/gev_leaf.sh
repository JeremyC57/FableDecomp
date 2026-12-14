#!/bin/bash
# gev_leaf.sh <payload dir> <work dir> : sandbox root_ev, strict leaf, plain headers (rows whose HEAD text is HEADER_POLICY under strict headers too)
source $S/wine/env.sh >/dev/null 2>&1; cd $S/held5/root_ev
unset LANDVERIFY_STRICT_HEADERS; export FABLE_ROOT=$S/held5/root_ev FABLE_HDR_OVERLAY=$S/held5/root_ev/rebuild/ovinc LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$2
timeout 3400 python3 tools/decomp_pipeline/linux_lane/lane_tools/vland.py $1/payload.json $1/oracle.tsv --recheck-landed > $1/grade.log 2>&1 </dev/null
