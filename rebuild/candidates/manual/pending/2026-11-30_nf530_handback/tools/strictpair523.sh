#!/usr/bin/env bash
# strictpair523.sh (NF523: + FABLE_HDR_OVERLAY on the new side only). strictpair485.sh <batch>: the r449d strict check. vland --recheck-landed with LANDVERIFY_STRICT_HEADERS=1 on runpair481's HEAD and new
# payloads (work/p_<b>h, work/p_<b>n), one LANDVERIFY_WORK path, from work/rsroot (FABLE_ROOT=rsroot). Logs work/strict_<b>{h,n}.log;
# a row PASS at HEAD and HEADER_POLICY in new is a header port (hold). Launch with nohup; each vland line carries its own timeout.
set -u
: ${S:?}; W=$S/w22/agentNF530; b=$1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
for k in h n; do
  python3 $CLEAN $W $W/work/wds_$b > /dev/null
  OV=""; [ $k = n ] && [ -d $W/HEADERS/rebuild/include ] && OV=$W/HEADERS/rebuild/include
  timeout 900 env FABLE_HDR_OVERLAY=$OV LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_WORK=$W/work/wds_$b python3 -u $LT/vland.py $W/work/p_${b}${k}/payload.json $W/work/p_${b}${k}/oracle.tsv --recheck-landed > $W/work/strict_${b}${k}.log 2>&1
done
python3 $CLEAN $W $W/work/wds_$b > /dev/null
echo STRICT_DONE > $W/work/strict_${b}.done
