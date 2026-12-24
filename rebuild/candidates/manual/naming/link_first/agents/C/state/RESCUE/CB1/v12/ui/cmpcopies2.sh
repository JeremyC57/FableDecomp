#!/bin/bash
# cmpcopies.sh LST: per row: vtgate2 verdict of obj/ROW.obj, and the differing pick-any copies that HEAD's object does not have -> cc_LST.txt
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/ui; LT=$S/lanes/CB1/ltools; T=$W/tools/decomp_pipeline/linux_lane/lane_tools
for a in $(cat $1); do
 f=$(awk -F'\t' -v a=$a '$1==a{print $3}' $D/rows.tsv | tail -1); fl=$(awk -F'\t' -v a=$a '$1==a{print $4}' $D/rows.tsv | tail -1 | sed 's/none//')
 if [ ! -f $D/obj_old/$a.obj ]; then (cd $W; git show HEAD:$f > $D/try/old_$a.cpp; nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $D/try/old_$a.cpp $D/obj_old/$a.obj -Irebuild/include $fl > $D/obj_old/$a.log 2>&1; rm -f $D/try/old_$a.cpp); fi
 lf=$(grep -m1 -oP '^// Leaf: *\K\S+' $D/src/$a.cpp); cd $T
 nice -n 19 python3 coordinator/vtgate2.py $D/obj/$a.obj > $D/obj/$a.vt 2>&1
 for k in obj_old obj; do nice -n 19 python3 pk_all/pk_all.py $D/$k/$a.obj $a "--leaf=$lf" --tsv 2>/dev/null | grep "^NEQ" | cut -f3,10 | sort -u > $D/try/$$.$k.neq; done
 echo "$a $(tail -1 $D/obj/$a.vt | cut -c1-40) | NEWNEQ $(comm -13 $D/try/$$.obj_old.neq $D/try/$$.obj.neq | tr '\t\n' ' ;' | cut -c1-900) | GONE $(comm -23 $D/try/$$.obj_old.neq $D/try/$$.obj.neq | wc -l) KEPT $(comm -12 $D/try/$$.obj_old.neq $D/try/$$.obj.neq | wc -l)"
 grep " BAD " $D/obj/$a.vt | cut -c1-200 | sed 's/^/    /'
done
