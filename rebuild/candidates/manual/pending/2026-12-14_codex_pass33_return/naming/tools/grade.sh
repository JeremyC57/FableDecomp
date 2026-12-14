#!/bin/bash
# grade.sh <groupdir> : new strict + HEAD plain grades, objcmp, pairs
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; L=tools/decomp_pipeline/linux_lane/lane_tools; T=$S/naming/tools; G=$1
rm -rf $G/wnew $G/whead
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$G/wnew timeout 7200 python3 $L/vland.py $G/new/payload.json $G/new/oracle.tsv --recheck-landed > $G/new/grade.log 2>&1 </dev/null
LANDVERIFY_WORK=$G/whead timeout 7200 python3 $L/vland.py $G/head/payload.json $G/head/oracle.tsv --recheck-landed > $G/head/grade.log 2>&1 </dev/null
python3 $T/cmp.py $G > /dev/null 2>&1; python3 $T/pairs.py $G new; python3 $T/pairs.py $G head
