#!/bin/bash
# rowcheck.sh <batchdir>: per row in rows.def: compile, compare with retail, xcheck relocations; write spec.tsv (col5 = the relocation set).
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
B=$1; P=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/scratch; : > $B/spec.tsv; : > $B/rowcheck.log
while IFS=$'\t' read a nm ln rest; do
  [ -z "$a" ] && continue; case "$a" in \#*) continue;; esac
  leaf=$(grep -m1 '^// Leaf:' $B/src/$a.cpp | awk '{print $3}'); cls=$(echo "$leaf" | sed 's/^?[^@]*@\(.*\)@@[A-Z].*/\1/')
  obj=$P/rc_$a.obj; rm -f $obj
  if ! $A/tools/clc.sh $B/src/$a.cpp $obj > $P/clc.out 2>&1; then echo "$a COMPILE_FAIL $(head -c 300 $P/clc.out)" | tee -a $B/rowcheck.log; continue; fi
  r=$(python3 $A/tools/rc.py $obj "$leaf" $a $ln | head -1)
  x=$(python3 $A/tools/xcheck.py $obj "$leaf" | tail -1)
  rel=$(llvm-objdump -dr --disassemble-symbols="$leaf" $obj | grep -i 'IMAGE_REL_I386' | awk '{print $NF}' | sort -u | paste -sd';')
  echo "$a $r $x" | tee -a $B/rowcheck.log
  printf '%s\t%s::%s\t%s\t%s\t%s\n' $a "$cls" $nm $ln "$leaf" "${rel:--}" >> $B/spec.tsv
done < $B/rows.def
