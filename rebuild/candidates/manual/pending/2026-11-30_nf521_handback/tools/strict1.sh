#!/usr/bin/env bash
# strict1.sh <tag> <addr...>: compile-only r449d strict run (LANDVERIFY_STRICT_HEADERS=1) of landed rows at HEAD, from work/rsroot. No lock (census).
: ${S:?}; W=$S/w22/agentNF521; t=$1; shift; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1 FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools; P=$W/work/st_$t; python3 $CLEAN $W $P > /dev/null; mkdir -p $P
python3 $LT/recheck.py $P "$@" > $P/recheck.log 2>&1
timeout 900 env LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_WORK=$P/wd python3 -u $LT/vland.py $P/payload.json $P/oracle.tsv --recheck-landed > $P/strict.log 2>&1
echo done > $P/done
