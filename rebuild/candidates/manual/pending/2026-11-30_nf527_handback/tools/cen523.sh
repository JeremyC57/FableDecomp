#!/usr/bin/env bash
# cen523.sh <tag> <rowsfile>: compile-only HEAD census: recheck.py payload of the rows, vland --recheck-landed into work/cen_<tag> (rsroot, FABLE_ROOT=rsroot).
: ${S:?}; W=$S/w22/agentNF527; t=$1; rf=$2; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
mkdir -p $W/work/pc_$t; python3 $LT/recheck.py $W/work/pc_$t $(cat $rf) > $W/work/pc_$t.log 2>&1
python3 $CLEAN $W $W/work/cen_$t > /dev/null 2>&1
timeout 900 env LANDVERIFY_WORK=$W/work/cen_$t python3 -u $LT/vland.py $W/work/pc_$t/payload.json $W/work/pc_$t/oracle.tsv --recheck-landed > $W/work/cen_$t.log 2>&1
echo done > $W/work/cen_$t.done
