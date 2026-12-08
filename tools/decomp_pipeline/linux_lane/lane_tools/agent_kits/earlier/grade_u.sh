#!/bin/bash
# grade_u.sh <unit>: grade payload.json (normal) and payload_relanded.json (--recheck-landed), strict
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF4; W=$S/w23/wt_DEF4; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
U=$A/batches/$1
$A/gen/chk.sh $U || { echo "clang pre-check failed: not grading"; exit 1; }
python3 $T/chunk_pool/oracle_from_exe.py $U/rows.tsv DEF_$1
python3 $T/chunk_pool/oracle_from_exe.py $U/rows_relanded.tsv DEF_$1rl
rm -rf $A/lvw_$1 $A/lvw_$1rl
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$1 \
  timeout 1800 python3 -u $T/vland.py $U/payload.json $S/batch/DEF_$1_oracle.tsv > $U/vland.log 2>&1
echo "EXIT $?" >> $U/vland.log
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$1rl \
  timeout 1800 python3 -u $T/vland.py $U/payload_relanded.json $S/batch/DEF_$1rl_oracle.tsv --recheck-landed > $U/vland_relanded.log 2>&1
echo "EXIT $?" >> $U/vland_relanded.log
