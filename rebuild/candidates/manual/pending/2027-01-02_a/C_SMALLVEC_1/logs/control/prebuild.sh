#!/bin/bash
# prebuild.sh : pk_all.py (copies of each object) and strongdef_check.py over the eight rows, by hand. The patch is applied for the run and taken back.
K=$L/kit_C_SMALLVEC_1; B=tools/decomp_pipeline/linux_lane/lane_tools; cd $W; export FABLE_ROOT=${W%/} FABLE_REPO=${W%/}; rm -rf $L/kit_C_SMALLVEC_1/pre; mkdir -p $K/pre/own_head $K/pre/kit
git apply --whitespace=nowarn $K/edits.patch || exit 1
R="0044c160 0044f6a0 00a7bf70 00a7dad0 00a7daf0 0066c000 0066c150 006fb8f0"; par() { case $1 in 0044f6a0) echo 0044c160;; 00a7dad0|00a7daf0) echo 00a7bf70;; 0066c150) echo 0066c000;; *) echo $1;; esac; }
printf 'thin\tparent\n' > $K/pre/kit/OPTION_S.tsv
for a in $R; do p=$(par $a); d=$K/pre/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; cp $K/o/$p.obj $d/$a.obj; cp $K/o/h_$a.obj $K/pre/own_head/$a.obj; [ $p = $a ] || printf '%s\t%s\n' $a $p >> $K/pre/kit/OPTION_S.tsv
  leaf=$(grep -h '^// Leaf:' rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1 | awk '{print $3}'); python3 -I -B $B/pk_all/pk_all.py $K/o/$p.obj $a "--leaf=$leaf" --tsv | awk -F'\t' -v a=$a '/^#/{next}{n[$1]++; if($1=="NEQ")print a,$0}END{for(k in n)printf "%s copies %s %d  ",a,k,n[k]; print ""}'; done
cp $K/SELF.tsv $K/pre/kit/SELF_SYMBOLS.tsv
nice -n 10 python3 $B/coordinator/kit/strongdef_check.py $K/pre/kit $K/pre $R 2>&1 | tail -25; echo "strongdef rc ${PIPESTATUS[0]}"
git apply -R --whitespace=nowarn $K/edits.patch; git status --short | head -3
