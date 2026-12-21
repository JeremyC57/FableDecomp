#!/bin/bash
# g4run.sh LIST LOG : gen_hdr candidates + try.sh (300 s, process-group kill) per row (addr \t X); stops at the first MATCH/RELOCATION_MATCH
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1; cd $D/g4
export TRY_TIMEOUT=200
while IFS=$'\t' read a x rest; do
  rm -f cand/${a}_*.cpp; python3 $D/tools/gen_hdr.py $a "$x" cand/$a > /dev/null 2>&1
  got=""
  for f in $(ls cand/${a}_*.cpp 2>/dev/null); do
    python3 $D/tools/tidy.py $f >/dev/null 2>&1
    g=$(bash $D/tools/try.sh $f $a 2>/dev/null | head -1)
    echo "$a $(basename $f) | $g" >> $2
    case "$g" in *"grade MATCH"*|*"grade RELOCATION_MATCH"*) got=$f; break;; *TIMEOUT*) break;; esac
  done
  echo "$a RESULT ${got:-NONE}" >> $2
done < $1
echo RUN_DONE >> $2
