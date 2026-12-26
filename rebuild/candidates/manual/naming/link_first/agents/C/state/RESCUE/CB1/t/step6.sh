#!/bin/bash
# step6.sh KIT DIR: gate step 6 (class tables) on every row, in the tree $W with the kit applied; DIR holds lv/ (objects of step 4) and own_head/ (HEAD objects of step56.py). VT_GONE.tsv emitters are not compiled here.
K=$KITS/$1; O=$2; cd $W || exit 1; LC=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; mkdir -p $O/vtem
[ -f $O/rb_head.tsv ] || git show HEAD:rebuild/oracles/reloc_bindings.tsv > $O/rb_head.tsv; export VTG_HEAD_BINDINGS=$O/rb_head.tsv; n=0; st=0
f() { grep -vE '^\s*[0-9]+ OK ' $1 | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }
for a in $(cat $K/rows.txt); do o=$O/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1))
 python3 $LC/vtgate2.py $o > $O/vt_$a.txt 2>&1; [ "$(tail -1 $O/vt_$a.txt)" = "GATE2 OK" ] && continue
 python3 $LC/vtgate2.py $O/own_head/$a.obj > $O/vthead_$a.txt 2>&1; diff <(f $O/vt_$a.txt) <(f $O/vthead_$a.txt) >/dev/null && { echo "$a same verdict as HEAD"; continue; }
 VTB_HEAD_OBJ=$O/own_head/$a.obj python3 $LC/vtbetter.py $a $O/vthead_$a.txt $O/vt_$a.txt $K/VT_GONE.tsv $O/vtem > $O/VTB_$a.txt 2>&1 && { echo "$a better than HEAD"; continue; }
 # as land_check.sh step 6: a VT_ACCEPT.tsv line and exactly the recorded verdict
 grep -qP "^$a\t" $K/VT_ACCEPT.tsv 2>/dev/null && diff <(f $O/vt_$a.txt) <(f $K/logs/vt_$a.expected) >/dev/null && { echo "$a as recorded in VT_ACCEPT.tsv"; continue; }
 echo "STOP6 $a"; grep STOP $O/VTB_$a.txt | cut -c1-420; st=1; done; echo "step6 $1: $n objects with class tables, exit $st"
