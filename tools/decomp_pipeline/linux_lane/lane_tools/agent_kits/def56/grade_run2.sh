#!/bin/bash
# grade_run.sh <run name>: clang gate, then vland --recheck-landed HEAD and new payloads, non-strict and strict (overlay $A/HEADERS)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF56; W=$S/w23/wt_DEF56; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; R=$A/runs/$1; K=$A/runwork/$1_work; [ -z "$HOV" ] && { [ -d $R/HEADERS ] && HOV=$R/HEADERS || HOV=$A/x/emptyhdr; }; mkdir -p $A/x/emptyhdr
cd $W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
CLG="clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w $(echo ${HOV:-$A/HEADERS} | tr ":" "\n" | sed "s/^/-I /") -I $W/rebuild/include -isystem $S/wine/vc71rtm/include"
# clang gate: fail only on clang errors the HEAD source (orig/) does not also produce (landed rows carry known clang false positives)
for f in $R/rows/*.cpp; do b=$(basename $f); o=$($CLG $f 2>&1 | grep "error:" | sed -E "s/^[^:]*:[0-9]+:[0-9]+: //" | grep -v "fable_string.h" | sort -u); h=""; [ -f $R/orig/$b ] && h=$($CLG $R/orig/$b 2>&1 | grep "error:" | sed -E "s/^[^:]*:[0-9]+:[0-9]+: //" | sort -u); n=$(comm -23 <(echo "$o") <(echo "$h") | grep .); [ -n "$n" ] && { echo "CLANG FAIL $f"; echo "$n" | head -5; exit 1; }; done
python3 $A/gen/mkrun_payload.py $R
for v in ${VS:-head new}; do for m in ns st; do
  rm -rf $K/lvw_${v}_$m
  if [ $m = st ]; then X="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1"; else X=""; fi
  env FABLE_ROOT=${ROOT:-$W} FABLE_HDR_OVERLAY=${HOV:-$A/HEADERS} $X LANDVERIFY_WORK=$K/lvw_${v}_$m timeout 900 python3 -u $T/vland.py $K/$v/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_${v}_$m.txt 2>&1
  echo "EXIT $?" >> $K/grade_${v}_$m.txt
done; done
