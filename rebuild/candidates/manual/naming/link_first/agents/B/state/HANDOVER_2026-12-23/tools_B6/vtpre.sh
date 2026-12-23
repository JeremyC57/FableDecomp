#!/bin/bash
# vtpre.sh KDIR : gate step 6 (vtgate2) before the gate, on KDIR/out/_work/obj/<address>.{new,head}.obj; stops when a row's verdict is not GATE2 OK and not its HEAD verdict (run with env2)
K=$1; cd $W || exit 1; bad=0; n=0; mkdir -p $K/vt; f() { grep -vE '^\s*[0-9]+ OK ' $1 | sed 's/^[0-9a-z.]*\.obj //'; }
for o in $K/out/_work/obj/*.new.obj; do a=$(basename $o .new.obj); [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1))
  cp $o $K/vt/$a.obj; python3 $LT/coordinator/vtgate2.py $K/vt/$a.obj > $K/vt/n_$a.txt 2>&1; [ "$(tail -1 $K/vt/n_$a.txt)" = "GATE2 OK" ] && continue
  cp $K/out/_work/obj/$a.head.obj $K/vt/$a.obj; python3 $LT/coordinator/vtgate2.py $K/vt/$a.obj > $K/vt/h_$a.txt 2>&1
  diff <(f $K/vt/n_$a.txt) <(f $K/vt/h_$a.txt) > /dev/null && continue; grep -qP "^$a\t" $K/out/VT_ACCEPT.tsv 2>/dev/null && continue; echo "$a vtgate2 differs from its HEAD verdict ($K/vt/n_$a.txt)"; bad=$((bad+1)); done
echo "vtpre: $n rows with a vftable, $bad stopping"; [ $bad = 0 ]
