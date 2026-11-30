#!/usr/bin/env bash
# headobj524.sh <tag> <list>: fresh HEAD objects of the rows in <list> (recheck.py payload + vland --recheck-landed) into work/wd_<tag>,
# from work/rsroot. For the definer link / census extras. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF527; t=$1; l=$2; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
mkdir -p $W/work/p_$t; python3 $LT/recheck.py $W/work/p_$t $(cat $l) > $W/work/p_$t.log 2>&1
python3 $CLEAN $W $W/work/wd_$t > /dev/null 2>&1
timeout 900 env LANDVERIFY_WORK=$W/work/wd_$t python3 -u $LT/vland.py $W/work/p_$t/payload.json $W/work/p_$t/oracle.tsv --recheck-landed > $W/work/vland_$t.log 2>&1
echo done > $W/work/headobj_$t.done
