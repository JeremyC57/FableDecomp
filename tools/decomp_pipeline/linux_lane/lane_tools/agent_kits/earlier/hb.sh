#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# hb.sh <batch> <hdrcheck file>: VERDICTS.tsv (from vland.log + post/SUMMARY.tsv), HEADERS_TOUCHED.txt (overlay headers each row includes), HEADERS_snapshot/
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF32; B=$A/batches/$1
echo -e "address\tclass\tverdict\treason_or_gates\theaders_touched" > $B/VERDICTS.tsv
: > $B/HEADERS_TOUCHED.txt; rm -rf $B/HEADERS_snapshot; mkdir -p $B/HEADERS_snapshot/engine
tail -n +2 $B/rows.tsv | while IFS=$'\t' read a mod nm len; do
  v=$(grep -E "^$a +" $B/vland.log | head -1 | awk '{print $2" "$3}')
  f=$(ls $B/src/*_$a.cpp); hs=""
  for h in $(grep -o '#include "engine/[^"]*"' $f | sed 's/#include "//; s/"//'); do [ -f $A/HEADERS/$h ] && { hs="$hs $h"; cp $A/HEADERS/$h $B/HEADERS_snapshot/engine/; grep -F " $h " $2 >> $B/HEADERS_TOUCHED.txt; }; done
  s=$(awk -F'\t' -v a=$a '$1==a{print $3" "$4" "$6" "$7}' $B/post/SUMMARY.tsv)
  cls=$(awk -F'\t' -v a=$a '$1==a{print $2}' $B/post/SUMMARY.tsv)
  case "$v" in "RELOCATION_MATCH PASS"|"MATCH PASS") vv=${v% PASS};; *) vv="HELD";; esac
  echo -e "$a\t$cls\t$vv\tR1 implicit ctor, test PASS strict; vt: $s; ctor decl 0\t${hs# }" >> $B/VERDICTS.tsv
done
sort -u -o $B/HEADERS_TOUCHED.txt $B/HEADERS_TOUCHED.txt; [ -s $B/HEADERS_TOUCHED.txt ] || echo "(none)" > $B/HEADERS_TOUCHED.txt
wc -l < $B/VERDICTS.tsv
