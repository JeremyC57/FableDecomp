#!/bin/bash
# survey.sh PAIRS OUT : compile each owner object (HEAD source, proot) once; report the grade of its copy of the pair's symbol
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1; cd $D/survey
cut -f2 $1 | sort -u | while read o; do
  [ -f $D/try/s_$o/out ] && continue
  f=$(ls $S/wt_mc1/rebuild/src/compiled/*/*/*_$o.cpp 2>/dev/null | head -1); [ -n "$f" ] || { echo "$o NOSRC" >> $2.log; continue; }
  cp $f s_$o.cpp; TRY_TIMEOUT=300 nice -n 15 bash $D/tools/try.sh s_$o.cpp $o >> $2.log 2>&1
done
while IFS=$'\t' read a o s; do
  l=$(grep -F " $s" $D/try/s_$o/out 2>/dev/null | grep -v "^#" | head -1 | awk '{print $1, $3, $5, $6}')
  printf '%s\t%s\t%s\n' $a $o "${l:-NONE}"
done < $1 > $2
echo SURVEY_DONE >> $2.log
