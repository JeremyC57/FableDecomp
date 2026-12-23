#!/bin/bash
# sib.sh SELF SIBLING_ADDR : candidate from a sibling landed row's #define/#include lines + the self's bound spelling; grade + pa vs each binder
source /opt/fable_lane/p9_b7.env; T=$S/p9_b7/tools; a=$1; s=$2
sf=$(ls $W/rebuild/src/compiled/00/${s:2:2}/*_$s.cpp | head -1)
awk -F'\t' -v a=$a '$2==a' $S/p9_b7/bind.tsv | while IFS=$'\t' read sp t rows; do
  c=$S/p9_b7/k72/src/sib_${a}_$s.cpp; python3 $T/mkinst.py $sf "$sp" $c >/dev/null; python3 $T/fcdefs.py "$sp" $c; sed -i "1i // Leaf: $sp" $c
  fl=$(grep -m1 '^// Flags:' $sf | sed 's#// Flags:##; s/none//' | tr ' ' '\n' | grep '^/' | tr '\n' ' ')
  echo "$a via $s [$fl] $(bash $T/cand.sh $c $a $rows | tr '\n' ' ')"
done
