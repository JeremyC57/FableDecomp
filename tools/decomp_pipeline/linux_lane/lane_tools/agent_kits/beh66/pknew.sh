#!/bin/bash
# pknew.sh <run> <lvw>: pk_all --row-length (spec col 3) --leaf=<self> --tsv on each new row object -> <run>/PK_post.tsv (+ logs/pk_full.txt)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; L=$2; : > $R/PK_post.tsv; : > $R/logs/pk_full.txt; export FABLE_ROOT=$W
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
while IFS=$'\t' read a c n leaf rest; do o=$(find $L -path "*/$a/$a.obj" | head -1)
  r=$(cd $W && env -u TMPDIR -u TMP python3 -I -B $T/pk_all/pk_all.py $o $a --leaf="$leaf" --row-length=$n --tsv 2>&1); echo "== $a" >> $R/logs/pk_full.txt; echo "$r" | cut -f1-10 >> $R/logs/pk_full.txt
  neq=$(echo "$r" | awk -F'\t' '$1 ~ /NEQ/' | wc -l); eq=$(echo "$r" | awk -F'\t' '$1 ~ /^EQ/' | wc -l); na=$(echo "$r" | awk -F'\t' '$1=="NOADDR"' | wc -l)
  echo -e "$a\tEQ=$eq\tNEQ=$neq\tNOADDR=$na" >> $R/PK_post.tsv; done < $R/spec.tsv
cat $R/PK_post.tsv
