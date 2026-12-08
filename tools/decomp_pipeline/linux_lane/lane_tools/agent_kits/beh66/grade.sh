#!/bin/bash
# grade.sh <batchdir> <tag>: precheck, build payload, oracle, vland (strict) with a cl watchdog (150 s per cl process of this grade).
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
B=$1; tag=$2
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
$A/tools/precheck.sh $B || exit 1
python3 $A/tools/build_batch.py $B || exit 1
cd $W
python3 $T/chunk_pool/oracle_from_exe.py $B/rows.tsv BEH66_$tag >/dev/null
rm -rf $A/lvw_$tag
FABLE_ROOT=$W FABLE_HDR_OVERLAY=${HOVL:-$A/HEADERS} LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$tag \
  timeout 1800 python3 -u $T/vland.py $B/payload.json $S/batch/BEH66_${tag}_oracle.tsv > $B/vland.log 2>&1 &
VP=$!
while kill -0 $VP 2>/dev/null; do
  for p in $(pgrep -f "lvw_$tag" 2>/dev/null); do
    c=$(ps -o comm= -p $p 2>/dev/null); et=$(ps -o etimes= -p $p 2>/dev/null | tr -d ' ')
    case "$c" in *cl.exe*|*cl*) if [ -n "$et" ] && [ "$et" -gt 150 ] && ps -o args= -p $p | grep -q 'cl.exe'; then echo "WATCHDOG kill $p ($et s)" | tee -a $B/watchdog.log; kill $p; fi;; esac
  done
  sleep 5
done
wait $VP; echo "vland exit $?"
grep -E '^[0-9a-f]{8} ' $B/vland.log
# relocation-symbol check: every row object must reference exactly operator new and ??0<Class>@@QAE@XZ (or spec column 5, ';'-joined)
python3 $A/tools/relocsym2.py "$B" "$A/lvw_$tag"
