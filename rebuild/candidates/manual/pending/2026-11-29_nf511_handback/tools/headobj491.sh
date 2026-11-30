#!/usr/bin/env bash
# headobj491.sh <tag> <addr...>: HEAD compiles (census-type: no locks) of landed rows into work/ho_<tag>/wd, so newname491 can read DEF / UND
# where the symbol cache keeps names only. recheck.py payload + vland --recheck-landed from work/rsroot. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF511; t=$1; shift
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools; mkdir -p $W/work/ho_$t
python3 $LT/recheck.py $W/work/ho_$t "$@" > $W/work/ho_$t/recheck.log 2>&1
timeout 900 env LANDVERIFY_WORK=$W/work/ho_$t/wd python3 -u $LT/vland.py $W/work/ho_$t/payload.json $W/work/ho_$t/oracle.tsv --recheck-landed > $W/work/ho_$t/vland.log 2>&1
echo done > $W/work/ho_$t.done
