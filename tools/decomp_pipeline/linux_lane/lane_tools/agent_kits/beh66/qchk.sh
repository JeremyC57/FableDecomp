#!/bin/bash
# qchk.sh <batchdir>: per spec row, compile (cl /O2 + row pragmas), leaf compare, vftable gate; one line per row.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
B=$1
while IFS=$'\t' read a c n leaf col5 vt; do
  r=$(NDIFF=6 $A/tools/cmp.sh $B/src/$a.cpp "$leaf" $a $n 2>&1 | head -1)
  g=$(python3 $A/tools/vtgate.py $A/scratch/cmp_$a.obj $c $vt 2>&1 | tail -1)
  rs=$(llvm-objdump -dr --disassemble-symbols="$leaf" $A/scratch/cmp_$a.obj 2>/dev/null | grep -E 'IMAGE_REL' | awk '{print $NF}' | sort | tr '\n' ';'); want=$(echo "$col5" | tr ';' '\n' | sort | tr '\n' ';')
  [ "$rs" = "$want" ] && rk=RELOC_OK || rk="RELOC_BAD($rs)"
  echo "$a $c | $r | $g | $rk"
done < $B/spec.tsv
