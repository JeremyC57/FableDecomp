#!/bin/bash
# evid6.sh <run>: regrade the run's new payload (strict) into runwork/<run>_work/lvw_ev, then per row: pk_all --leaf (pk_new_<a>.tsv),
# .drectve v the HEAD object (lc/r6_<run>/headwd, when land_check got that far), strong (sel 1 / non-COMDAT) defined symbols (definers_<a>.txt)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF4; W=$S/w23/wt_DEF4; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; r=$1; R=$A/runs/$r; K=$A/runwork/${r}_work; E=$R/evidence
cd $W; while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $K/lvw_ev
env FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$K/lvw_ev timeout 900 python3 -u $T/vland.py $K/new/payload.json $K/head/oracle.tsv --recheck-landed > $K/grade_ev.txt 2>&1
grep -E '^[0-9a-f]{8} +(RELOC|HEADER|LEAF|MATCH)' $K/grade_ev.txt
for a in $(cat $R/rows.txt); do
  o=$(find $K/lvw_ev -name "$a.obj" | head -1); lf=$(grep -m1 '^// Leaf: ' $R/rows/$a.cpp | cut -d' ' -f3)
  python3 $T/pk_all/pk_all.py $o $a --tsv --merge-anon --fold-eg --leaf=$lf > $E/pk_new_$a.tsv 2>&1
  echo "$a pk: $(grep -c . $E/pk_new_$a.tsv) lines, NEQ $(grep -c -w NEQ $E/pk_new_$a.tsv)"
  h=$(find $A/lc/$r/headwd -name "$a.obj" 2>/dev/null | head -1)
  dn=$(objdump -s -j .drectve $o 2>/dev/null | tail -n +5 | md5sum | cut -c1-8)
  if [ -n "$h" ]; then dh=$(objdump -s -j .drectve $h 2>/dev/null | tail -n +5 | md5sum | cut -c1-8); else dh=none; fi
  { echo "$a drectve head=$dh new=$dn $([ "$dh" = "$dn" ] && echo EQUAL || echo DIFFERENT)"; objdump -s -j .drectve $o | tail -n +5; } > $E/drectve_$a.txt
  head -1 $E/drectve_$a.txt
  python3 $A/gen/comdatsel.py $o | awk -F'\t' '$3=="sel=1" || $3=="sel=-"' > $E/definers_$a.txt
  echo "$a strong/non-COMDAT defined: $(cut -f1 $E/definers_$a.txt | tr '\n' ' ' | cut -c1-400)"
done
