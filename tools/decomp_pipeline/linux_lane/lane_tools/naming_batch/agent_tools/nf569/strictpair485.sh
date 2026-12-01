#!/usr/bin/env bash
# strictpair485.sh <batch>: the r449d strict check. vland --recheck-landed with LANDVERIFY_STRICT_HEADERS=1 on runpair481's HEAD and new
# payloads (work/p_<b>h, work/p_<b>n), one LANDVERIFY_WORK path, from work/rsroot (FABLE_ROOT=rsroot). Logs work/strict_<b>{h,n}.log;
# a row PASS at HEAD and HEADER_POLICY in new is a header port (hold). Launch with nohup; each vland line carries its own timeout.
set -u
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
: ${S:?}; W=$S/w22/agentNF569; b=$1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
for k in h n; do
  python3 $CLEAN $W $W/work/wds_$b > /dev/null
  timeout 900 env LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_WORK=$W/work/wds_$b python3 -u $LT/vland.py $W/work/p_${b}${k}/payload.json $W/work/p_${b}${k}/oracle.tsv --recheck-landed > $W/work/strict_${b}${k}.log 2>&1
done
python3 $CLEAN $W $W/work/wds_$b > /dev/null
echo STRICT_DONE > $W/work/strict_${b}.done
