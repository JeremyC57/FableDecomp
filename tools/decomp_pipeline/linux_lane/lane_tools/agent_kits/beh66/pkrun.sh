#!/bin/bash
# pkrun.sh <lvw root> <SELF_SYMBOLS.tsv> <out>: pk_all --leaf=<self> --tsv on every row object, NEQ lines summarised.
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
export FABLE_ROOT=${FR:-$W}   # BEH27: pk_all reads FABLE_ROOT (env.sh points it at the main repo)
L=$1; SS=$2; O=$3; : > $O
tail -n +2 $SS | while IFS=$'\t' read a sym st lg; do
  o=$(find $L -path "*/$a/$a.obj" | head -1); [ -z "$o" ] && { echo "$a NOOBJ" >> $O; continue; }
  r=$(cd $W && env -u TMPDIR -u TMP python3 -I -B $T/pk_all/pk_all.py $o $a --leaf="$sym" --tsv 2>&1)
  neq=$(echo "$r" | awk -F'\t' '$1 ~ /NEQ/' | wc -l); eq=$(echo "$r" | awk -F'\t' '$1 ~ /^EQ/' | wc -l); na=$(echo "$r" | awk -F'\t' '$1=="NOADDR"' | wc -l)
  echo -e "$a\tEQ=$eq\tNEQ=$neq\tNOADDR=$na\t$(echo "$r" | awk -F'\t' '$1 ~ /NEQ/ {print $NF" leaf="$(NF-2)" reach="$(NF-1)}' | tr '\n' ';' | cut -c1-300)" >> $O
done
