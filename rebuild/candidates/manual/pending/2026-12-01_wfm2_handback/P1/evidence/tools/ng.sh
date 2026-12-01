#!/usr/bin/env bash
# ng.sh <addr>... : name_gate on P1 rows (S redirected into work/ngS so the tool writes inside P1) -> work/pay/<addr>/name_gate.txt
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
P=$S/w22/wfm2/P1; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
RS=$S; mkdir -p $P/work/ngS/batch $P/work/ngS/wine/ng
for a in "$@"; do
  [ -e $RS/LANDING_IN_PROGRESS ] && { echo "$a LANDING_IN_PROGRESS skipped"; continue; }
  cp $P/work/pay/$a/oracle.tsv $P/work/ngS/batch/${a}_oracle.tsv
  leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $P/rows/$a.cpp)
  fl=$(grep -m1 -oP '^//\s*Flags:\K.*' $P/rows/$a.cpp | tr ' ' '\n' | grep '^/' | grep -v -x -e /O2 -e /Oy -e /W3 | tr '\n' ' ')
  X=""; [ -n "$fl" ] && X="--flags $fl"
  D=""; [ -s $P/DESCRIPTIVE.tsv ] && D="--descriptive $P/DESCRIPTIVE.tsv"
  S=$P/work/ngS timeout 900 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py $a $P/rows/$a.cpp "$leaf" --test $P/tests/${a}_test.cpp $D $X > $P/work/pay/$a/name_gate.txt 2>&1 < /dev/null
  echo "== $a: $(tail -1 $P/work/pay/$a/name_gate.txt)"; grep -E "^\s*(FAIL|DEBT|DESC)" $P/work/pay/$a/name_gate.txt | cut -c1-260
done
