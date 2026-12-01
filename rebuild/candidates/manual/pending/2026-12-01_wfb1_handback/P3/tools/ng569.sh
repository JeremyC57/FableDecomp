#!/usr/bin/env bash
# ng569.sh <batch>: name_gate HEAD (orig/) v new (rows/) per row, from work/rsroot with S=work/fakeS (name_gate's compiles land in
# $S/wine/ng, inside this folder), FABLE_ROOT=rsroot, LANDVERIFY_WORK=work/lv. Evidence in batches/<b>/evidence/name_gate/.
set -u
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
: ${S:?}; W=$S/w22/wfb1/P3; b=$1; B=$W/batches/$b; E=$B/evidence/name_gate; mkdir -p $E
source $S/wine/env.sh >/dev/null 2>&1; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
export S=$W/work/fakeS LANDVERIFY_WORK=$W/work/lv; mkdir -p $S/wine/ng $LANDVERIFY_WORK
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
for a in $(cat $B/rows.txt); do
  for k in head new; do
    d=$([ $k = head ] && echo orig || echo rows); f=$B/$d/$a.cpp
    L=$(grep -m1 -o '^// Leaf: .*' $f | sed 's|// Leaf: ||; s/[[:space:]]*$//')
    [ $k = head ] && L=$(awk -F'\t' -v a=$a '$1==a{print $2}' $W/work/HEADLEAF.tsv)   # WN1A: HEAD self from the tracker
    FL=$(grep -m1 -o '^// Flags: .*' $f | sed 's|// Flags: ||' | grep -oE '/[A-Za-z0-9:-]+' | tr '\n' ' ')
    timeout 900 python3 $LT/name_gate.py $a $f "$L" ${FL:+--flags $FL} > $E/${k}_$a.txt 2>&1
  done
  echo -e "$a\tHEAD $(tail -1 $E/head_$a.txt)\tNEW $(tail -1 $E/new_$a.txt)" >> $E/SUMMARY.txt
done
