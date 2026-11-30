#!/usr/bin/env bash
# cen519.sh <tag> <addrfile>: compile-only HEAD census (no lock): recheck.py payload of the listed landed rows, vland --recheck-landed from
# work/rsroot (FABLE_ROOT sandbox) into work/tc_<tag>/wd. Launch with nohup; one heavy job at a time.
: ${S:?}; W=$S/w22/agentNF525; t=$1; af=$2; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
python3 $CLEAN $W $W/work/tc_$t > /dev/null 2>&1; mkdir -p $W/work/tc_$t
python3 $LT/recheck.py $W/work/tc_$t $(cat $af) > $W/work/tc_$t/recheck.log 2>&1
timeout 900 env LANDVERIFY_WORK=$W/work/tc_$t/wd python3 -u $LT/vland.py $W/work/tc_$t/payload.json $W/work/tc_$t/oracle.tsv --recheck-landed > $W/work/tc_$t/vland.log 2>&1
echo done > $W/work/tc_$t/done
