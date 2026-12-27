#!/bin/bash
# calltgt.sh KIT [OBJDIR LST HAND]: runs CB2's lanes/CB2/tools/calltgt.py, unchanged, on the built objects of a kit (out/KIT/_work/obj) or on trial objects (ROW.{n,h}.obj, copied under the names it reads)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=$1; C=$L/ct_$K; rm -rf "${C:?}"; mkdir -p $C; cd $S/wt_coord; export FABLE_EXE
if [ -n "$2" ]; then O=$C; cp $3 $C/rows; for a in $(cat $3); do cp $2/$a.n.obj $C/$a.new.obj; cp $2/$a.h.obj $C/$a.head.obj 2>/dev/null; done; awk -F'\t' '$1==$4{print $1"\t"$3}' $4 > $C/names
else O=$C; tr -s ' \n' '\n' < $KITS/$K/rows.txt | grep . > $C/rows; awk -F'\t' '$1~/^[0-9a-f]{8}$/&&$2{print $1"\t"$2}' $L/out/$K/SELF_SYMBOLS.tsv > $C/names   # all rows; a new row's object comes from the gate's own compile (s56_K/lv), its name from the Leaf line
for a in $(cat $C/rows); do b=$L/out/$K/_work/obj/$a; if [ -f $b.new.obj ]; then cp $b.new.obj $C/$a.new.obj; [ -f $b.head.obj ] && cp $b.head.obj $C/$a.head.obj; else cp $L/s56_$K/lv/${a:0:2}/${a:2:2}/$a/$a.obj $C/$a.new.obj; echo "$a from s56"; fi
grep -q "^$a" $C/names || { n=$(grep -hoP "^// Leaf: *\K\S+" $KITS/$K/stage/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp 2>/dev/null); [ -n "$n" ] && printf '%s\t%s\n' $a "$n" >> $C/names || echo "$a without a name of the kit"; }; done; fi
echo "$K rows $(grep -c . $C/rows) kit names $(grep -c . $C/names)"; PYTHONDONTWRITEBYTECODE=1 python3 $S/lanes/CB2/tools/calltgt.py $K $O $O $C/names,$S/research/gs/selfnames.tsv,$S/research/gs/leafhomes.tsv $C/rows; r=$?; rm -rf "${C:?}"; exit $r
