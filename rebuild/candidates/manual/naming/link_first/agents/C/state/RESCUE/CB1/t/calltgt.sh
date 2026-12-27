#!/bin/bash
# calltgt.sh KIT [OBJDIR LST HAND]: runs CB2's lanes/CB2/tools/calltgt.py, unchanged, on the built objects of a kit (out/KIT/_work/obj) or on trial objects (ROW.{n,h}.obj, copied under the names it reads)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=$1; C=$L/ct_$K; rm -rf "${C:?}"; mkdir -p $C; cd $S/wt_coord; export FABLE_EXE
if [ -n "$2" ]; then O=$C; cp $3 $C/rows; for a in $(cat $3); do cp $2/$a.n.obj $C/$a.new.obj; cp $2/$a.h.obj $C/$a.head.obj 2>/dev/null; done; awk -F'\t' '$1==$4{print $1"\t"$3}' $4 > $C/names
else O=$L/out/$K/_work/obj; awk -F'\t' 'NR>1&&$1{print $1}' $L/out/$K/OWNERS.tsv > $C/rows; awk -F'\t' '$1~/^[0-9a-f]{8}$/&&$2{print $1"\t"$2}' $L/out/$K/SELF_SYMBOLS.tsv > $C/names; fi
echo "$K rows $(grep -c . $C/rows) kit names $(grep -c . $C/names)"; PYTHONDONTWRITEBYTECODE=1 python3 $S/lanes/CB2/tools/calltgt.py $K $O $O $C/names,$S/research/gs/selfnames.tsv,$S/research/gs/leafhomes.tsv $C/rows; r=$?; rm -rf "${C:?}"; exit $r
