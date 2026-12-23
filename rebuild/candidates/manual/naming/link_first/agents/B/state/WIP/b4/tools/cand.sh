#!/bin/bash
# cand.sh SRC SELF [binders,comma] : grade SRC as SELF; compile each binder (with its // Flags line) and pa.sh against it
source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; src=$1; a=$2
b=${3:-$(awk -F'\t' -v a=$a '$1==a{print $2}' $S/p9_b4/unk_single.tsv)}
echo "self: $(bash $T/try.sh $src $a | head -1)"; so=$S/p9_b4/try/$(basename $src .cpp)_$a/$a.obj
for x in ${b//,/ }; do f=$(ls $W/rebuild/src/compiled/00/${x:2:2}/*_$x.cpp | head -1); fl=$(grep -m1 '^// Flags:' $f | sed 's#// Flags:##; s/none//' | tr ' ' '\n' | grep '^/' | tr '\n' ' ')
  bo=$S/p9_b4/try/$(basename $f .cpp)_$x/$x.obj; [ -f $bo ] || bash $T/try.sh $f $x $fl > /dev/null
  echo "binder $x [$fl] $(bash $T/pa.sh $so $bo | tail -3 | tr '\n' ' ')"; done
