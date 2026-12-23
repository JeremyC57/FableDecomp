#!/bin/bash
# vtpre.sh KDIR : gate step 6 (vtgate2 + vtbetter, rule of 2026-12-22) before the gate, on KDIR/out/_work/obj/<address>.{new,head}.obj; emitters of VT_GONE.tsv from KDIR/vt/em
# As in the gate, the kit's TABLE_CHANGES.tsv is applied to reloc_bindings.tsv first (put back at the end), HEAD's bindings come from the clean copy, and a kit row's own new object is its emitter.
B=LANEROOT/p9_b7; K=$1; cd $W || exit 1; bad=0; n=0; L=""; mkdir -p $K/vt/em; rb=rebuild/oracles/reloc_bindings.tsv; git show HEAD:$rb > $K/vt/bind_head.tsv; export VTG_HEAD_BINDINGS=$K/vt/bind_head.tsv; C=$LT/coordinator
[ -z "$(git status --porcelain -- rebuild/oracles)" ] || { echo "vtpre: rebuild/oracles is not clean"; exit 1; }
[ ! -s $K/out/TABLE_CHANGES.tsv ] || FABLE_ROOT=$W python3 $LT/naming_batch/apply_table.py $K/out/TABLE_CHANGES.tsv > $K/vt/apply.log 2>&1 || { echo "vtpre: apply_table"; git checkout -q -- rebuild/oracles; exit 1; }
[ ! -d $B/vtq/n/em ] || cp -n $B/vtq/n/em/*.txt $K/vt/em/ 2>/dev/null
for o in $K/out/_work/obj/*.new.obj; do a=$(basename $o .new.obj); [ "$(llvm-objdump -t $o $K/out/_work/obj/$a.head.obj 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1)); L="$L $a"
  cp $o $K/vt/$a.obj; python3 $C/vtgate2.py $K/vt/$a.obj > $K/vt/n_$a.txt 2>&1; cp $K/vt/n_$a.txt $K/vt/em/vt_$a.txt; cp $K/vt/n_$a.txt $K/vt/em/$a.txt; done
for a in $L; do [ "$(tail -1 $K/vt/n_$a.txt)" = "GATE2 OK" ] && continue
  cp $K/out/_work/obj/$a.head.obj $K/vt/$a.obj; python3 $C/vtgate2.py $K/vt/$a.obj > $K/vt/h_$a.txt 2>&1
  VTB_HEAD_OBJ=$K/vt/$a.obj python3 $C/vtbetter.py $a $K/vt/h_$a.txt $K/vt/n_$a.txt $K/VT_GONE.tsv $K/vt/em > $K/vt/b_$a.txt 2>&1 && continue; echo "$a vtbetter stops ($K/vt/b_$a.txt)"; bad=$((bad+1)); done
git checkout -q -- rebuild/oracles; echo "vtpre: $n rows with a vftable, $bad stopping"; [ $bad = 0 ]
