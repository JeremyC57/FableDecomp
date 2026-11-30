#!/usr/bin/env bash
# headobj509.sh <tag> <addr...>: compile-only HEAD objects (no lock: link set / census) of landed rows through recheck.py + vland
# --recheck-landed in work/wd_<tag> (from work/rsroot, FABLE_ROOT=rsroot). Log work/vland_<tag>.log. Launch with nohup.
set -u
: ${S:?}; W=$S/w22/agentNF513; t=$1; shift; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
mkdir -p $W/work/p_$t; python3 $LT/recheck.py $W/work/p_$t "$@" > $W/work/p_$t.log 2>&1
python3 $CLEAN $W $W/work/wd_$t > /dev/null
timeout 900 env LANDVERIFY_WORK=$W/work/wd_$t python3 -u $LT/vland.py $W/work/p_$t/payload.json $W/work/p_$t/oracle.tsv --recheck-landed > $W/work/vland_$t.log 2>&1
echo done > $W/work/headobj_$t.done
