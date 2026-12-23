#!/bin/bash
# ownhead.sh KDIR KITNAME LIST [TREE] : step 7c for owners whose own source is unchanged (header includers): HEAD's object compiled in TREE (default wt3) with cc.py as in the gate, against the builder's new object
source LANEROOT/p9_b6/env3; P=$S/p9_b6; K=$P/$1; NR=$S/codex_review/kits/$2; T=${4:-$P/wt3}; mkdir -p $K/ownh; LC=$T/tools/decomp_pipeline/linux_lane/lane_tools/coordinator; cd $T || exit 1; bad=0; n=0
one(){ a=$1; src=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); fl=$(sed -n "/Address = '$a'/,/}/p" rebuild/build_candidates.ps1 | sed -n "s/.*CompilerFlags = '\(.*\)'.*/\1/p"); nice -n 12 python3 -I $LT/c32x/fx/cc.py $src $K/ownh/$a.obj $fl > $K/ownh/$a.log 2>&1; }
export -f one; export K LT; xargs -P 2 -n 1 bash -c 'one $0' < $P/$3
for a in $(cat $P/$3); do n=$((n+1)); [ -f $K/ownh/$a.obj ] || { bad=$((bad+1)); echo "$a no HEAD object: $(tail -1 $K/ownh/$a.log | cut -c1-150)"; continue; }; O=$K/out/_work/obj/$a.new.obj
 awk -F'\t' -v a=$a '(NR==1 || $3=="" || $3""==a"") && $1 !~ /^\$[LT]/' $NR/RENAME.tsv > $K/ownh/R_$a.tsv
 python3 $LC/kit/lmap.py --tables $K/ownh/$a.obj $O $K/ownh/R_$a.tsv | awk -F'\t' -v a=$a '{print $1"\t"$2"\t"a"\tlabel"}' >> $K/ownh/R_$a.tsv
 python3 $LC/objeq_rename.py $K/ownh/$a.obj $O $K/ownh/R_$a.tsv > $K/ownh/$a.txt 2>&1 || { bad=$((bad+1)); echo "$a not object-equal to HEAD: $(tail -1 $K/ownh/$a.txt | cut -c1-160)"; }; done
echo "ownhead: $n owners with unchanged source, $bad stopping"; [ $bad = 0 ]
