#!/bin/bash
# prebuild.sh : pk_all.py (copies of each object) and strongdef_check.py over the rows of the kit, by hand. The patch is applied for the run and taken back.
K=$L/kit_C_NAMES2_1; B=tools/decomp_pipeline/linux_lane/lane_tools; cd $W; export FABLE_ROOT=${W%/} FABLE_REPO=${W%/}; rm -rf $L/kit_C_NAMES2_1/pre; mkdir -p $K/pre/own_head $K/pre/kit
git apply --whitespace=nowarn $K/edits.patch || exit 1
R="0041ac20 0041c090 0041c0e0 0041c150 0041c700 0042ebb6 0042fc66 00655230 006a2ba0 006d4d10 007f3de0 0090ba20 009a0880 009ff8d0 00a2d050 00a4ab10 00b2eec0 00c46ed0 00cbeeb0 00cd23da"; par() { case $1 in 0041c0e0|0041c150|0041c700) echo 0041c090;; 009a0880) echo 0099ec70;; *) echo $1;; esac; }
printf 'thin\tparent\n' > $K/pre/kit/OPTION_S.tsv
for a in $R; do p=$(par $a); d=$K/pre/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; cp $K/o/$p.obj $d/$a.obj; cp $K/o/h_$a.obj $K/pre/own_head/$a.obj; [ $p = $a ] || printf '%s\t%s\n' $a $p >> $K/pre/kit/OPTION_S.tsv
  leaf=$(grep -h '^// Leaf:' rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1 | awk '{print $3}'); python3 -I -B $B/pk_all/pk_all.py $K/o/$p.obj $a "--leaf=$leaf" --tsv | awk -F'\t' -v a=$a '/^#/{next}{n[$1]++; if($1=="NEQ")print a,$0}END{for(k in n)printf "%s copies %s %d  ",a,k,n[k]; print ""}'; done
cp $K/SELF.tsv $K/pre/kit/SELF_SYMBOLS.tsv
nice -n 10 python3 $B/coordinator/kit/strongdef_check.py $K/pre/kit $K/pre $R 2>&1 | tail -25; echo "strongdef rc ${PIPESTATUS[0]}"
git apply -R --whitespace=nowarn $K/edits.patch; git status --short | head -3
