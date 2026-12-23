#!/bin/bash
# vtacc.sh ENVFILE KDIR KITNAME : gate step 6 before the gate WITH the kit's tables applied (vtpre.sh reads HEAD's tables); prints every row whose verdict is neither OK nor HEAD's, and writes logs/vt_<addr>.expected
# for the rows of the kit's VT_ACCEPT.tsv (a line needs the coordinator's permission first)
source $1; K=$2; KN=$3; NR=$FABLE_KITS_OUT/$KN; L=$K/vtacc; cd $W || exit 1; VG=$K/VT_GONE.tsv
VC=$LT/coordinator; [ -f $VC/vtbetter.py ] || { VC=LANEROOT/sr/vtfix; echo 'note: base without vtbetter.py, using sr/vtfix'; }
 rm -rf $L; mkdir -p $L
TB="rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv"; mkdir -p $L/keep; for f in $TB; do cp $f $L/keep/; done; export VTG_HEAD_BINDINGS=$L/keep/reloc_bindings.tsv
trap 'for f in $TB; do cp $L/keep/$(basename $f) $W/$f; done' EXIT
if [ "$(grep -vc '^action' $NR/TABLE_CHANGES.tsv)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py $NR/TABLE_CHANGES.tsv > $L/apply.log 2>&1; grep -q 'misses 0' $L/apply.log || { echo "step5 pre-check: apply_table failed ($L/apply.log)"; exit 1; }; fi
python3 - $NR/SELF_SYMBOLS.tsv <<'PY'
import sys
p='rebuild/oracles/self_symbols.tsv'; L=open(p,encoding='utf-8').read().rstrip('\n').split('\n')
new={l.split('\t')[0]:l for l in open(sys.argv[1],encoding='utf-8').read().split('\n') if l.strip() and not l.startswith('address')}
have={l.split('\t')[0] for l in L}; L=[new.get(l.split('\t')[0],l) for l in L]+[l for a,l in new.items() if a not in have]
open(p,'w',encoding='utf-8').write('\n'.join(L)+'\n')
PY
M() { grep -vE '^\s*[0-9]+ OK ' $1 | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }; bad=0; n=0; acc=0
for o in $K/out/_work/obj/*.new.obj; do a=$(basename $o .new.obj); [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1))
  cp $o $L/$a.obj; python3 $VC/vtgate2.py $L/$a.obj > $L/n_$a.txt 2>&1; v=$(tail -1 $L/n_$a.txt)
  cp $K/out/_work/obj/$a.head.obj $L/$a.obj; python3 $VC/vtgate2.py $L/$a.obj > $L/h_$a.txt 2>&1; diff <(M $L/n_$a.txt) <(M $L/h_$a.txt) > /dev/null && continue
  for e in $(python3 $VC/vtbetter.py --emitters $a $VG 2>/dev/null); do [ -f $L/vt_$e.txt ] && continue; if [ -f $K/out/_work/obj/$e.new.obj ]; then cp $K/out/_work/obj/$e.new.obj $L/$e.obj; else bash $S/p9_b6/tools/tryw.sh $(ls $S/p9_b6/wt3/rebuild/src/compiled/*/*/*_$e.cpp) $e >/dev/null; cp $S/p9_b6/w2/try/$e/$e.obj $L/$e.obj; fi; python3 $VC/vtgate2.py $L/$e.obj > $L/vt_$e.txt 2>&1; done
  cp $K/out/_work/obj/$a.head.obj $L/$a.head.o; if VTB_HEAD_OBJ=$L/$a.head.o python3 $VC/vtbetter.py $a $L/h_$a.txt $L/n_$a.txt $VG $L > $L/b_$a.txt 2>&1; then tail -1 $L/b_$a.txt; continue; fi
  [ "$v" = "GATE2 OK" ] && { echo "$a is OK; not in VT_GONE.tsv (the gate does not ask):"; grep STOP $L/b_$a.txt | cut -c1-250; continue; }
  if grep -qP "^$a\t" $NR/VT_ACCEPT.tsv 2>/dev/null; then cp $L/n_$a.txt $NR/logs/vt_$a.expected; acc=$((acc+1)); continue; fi
  echo "$a verdict is not HEAD's ($L/n_$a.txt): new lines"; diff <(M $L/h_$a.txt | sort) <(M $L/n_$a.txt | sort) | grep '^>' | cut -c1-330; bad=$((bad+1)); done
rm -f $L/*.obj; echo "vtacc: $n rows with a vftable, $acc accepted, $bad stopping"; [ $bad = 0 ]
