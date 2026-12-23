#!/bin/bash
# ownpre.sh KDIR KITNAME : gate step 7c before the gate: an owner without a LEAFEQ.tsv line must be object-equal to HEAD under RENAME.tsv (run with env2, after kitfin)
K=$1; NR=$FABLE_KITS_OUT/$2; cd $W || exit 1; LC=$LT/coordinator; bad=0; n=0; mkdir -p $K/own; rm -f $K/inc_own.txt
for a in $(tail -n +2 $NR/OWNERS.tsv | cut -f1); do grep -qP "^$a\t" $NR/LEAFEQ.tsv 2>/dev/null && continue; n=$((n+1)); O=$K/out/_work/obj
 s=$(git ls-files "rebuild/src/compiled/*_$a.cpp"); git diff --quiet HEAD -- "$s" && { echo $a >> $K/inc_own.txt; continue; }
 awk -F'\t' -v a=$a '(NR==1 || $3=="" || $3""==a"") && $1 !~ /^\$[LT]/' $NR/RENAME.tsv > $K/own/R_$a.tsv
 python3 $LC/kit/lmap.py --tables $O/$a.head.obj $O/$a.new.obj $K/own/R_$a.tsv | awk -F'\t' -v a=$a '{print $1"\t"$2"\t"a"\tlabel"}' > $K/own/L_$a.tsv; cat $K/own/L_$a.tsv >> $K/own/R_$a.tsv
 python3 $LC/objeq_rename.py $O/$a.head.obj $O/$a.new.obj $K/own/R_$a.tsv > $K/own/$a.txt 2>&1 || { bad=$((bad+1)); echo "$a no LEAFEQ line and not object-equal: $(tail -1 $K/own/$a.txt | cut -c1-120)"; }; done
[ -s $K/inc_own.txt ] && { bash LANEROOT/p9_b6/tools/ownhead.sh $(basename $K) $2 $(basename $K)/inc_own.txt || bad=$((bad+1)); }   # header includers: against an object of the HEAD tree wt3 (its headers must be HEAD's)
echo "ownpre: $n owners without a LEAFEQ line, $bad stopping"; [ $bad = 0 ]
