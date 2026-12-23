#!/bin/bash
# vttry.sh OBJBASE [VT_GONE.tsv] : the gate's vtgate2, then vtbetter; gate step 6's question on trial objects OBJBASE/{n,h} with HEAD's tables (tree wt2): rows whose vtgate2 verdict is neither OK nor HEAD's; a kit's own renames can show as false BAD lines
B=$(realpath $1); source LANEROOT/p9_b6/env2; cd $W || exit 1; V=$B/vt; mkdir -p $V; n=0; bad=0; M() { grep -vE '^\s*[0-9]+ OK ' $1 | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }
for o in $B/n/*.obj; do a=$(basename $o .obj); [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1))
 cp $o $V/$a.obj; nice -n 14 python3 $LT/coordinator/vtgate2.py $V/$a.obj > $V/n_$a.txt 2>&1; [ "$(tail -1 $V/n_$a.txt)" = "GATE2 OK" ] && continue
 cp $B/h/$a.obj $V/$a.obj; nice -n 14 python3 $LT/coordinator/vtgate2.py $V/$a.obj > $V/h_$a.txt 2>&1; diff <(M $V/n_$a.txt) <(M $V/h_$a.txt) > /dev/null && continue
 cp $B/h/$a.obj $V/$a.obj; VTB_HEAD_OBJ=$V/$a.obj python3 $LT/coordinator/vtbetter.py $a $V/h_$a.txt $V/n_$a.txt ${2:-/dev/null} $V > $V/b_$a.txt 2>&1 && { tail -1 $V/b_$a.txt; continue; }; grep -m3 STOP $V/b_$a.txt | cut -c1-250
 echo "$a not HEAD's verdict:"; diff <(M $V/h_$a.txt | sort) <(M $V/n_$a.txt | sort) | grep '^>' | cut -c1-260; bad=$((bad+1)); done
rm -f $V/*.obj; echo "vttry: $n rows with a vftable, $bad to look at"
