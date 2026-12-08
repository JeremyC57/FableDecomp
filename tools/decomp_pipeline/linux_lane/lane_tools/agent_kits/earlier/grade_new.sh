#!/bin/bash
# grade_run.sh <run name>: clang gate, then vland --recheck-landed HEAD and new payloads, non-strict and strict (overlay $A/HEADERS)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF4; W=$S/w23/wt_DEF4; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; R=$A/runs/$1; K=$A/runwork/$1_work
cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
for f in $R/rows/*.cpp; do o=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $f 2>&1); [ -n "$o" ] && { echo "CLANG FAIL $f"; echo "$o" | head -5; exit 1; }; done
python3 $A/gen/mkrun_payload.py $R
for v in new; do for m in ${MODES:-ns st}; do
  rm -rf $K/lvw_${v}_$m
  if [ $m = st ]; then X="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1"; else X=""; fi
  env FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS $X LANDVERIFY_WORK=$K/lvw_${v}_$m timeout 900 python3 -u $T/vland.py $K/$v/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_${v}_$m.txt 2>&1
  echo "EXIT $?" >> $K/grade_${v}_$m.txt
done; done
