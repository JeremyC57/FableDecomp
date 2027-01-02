#!/bin/bash
# prebuild.sh : pk_all.py (copies of each object) and strongdef_check.py over the rows of the kit, by hand. The patch is applied for the run and taken back.
B=tools/decomp_pipeline/linux_lane/lane_tools; cd $W; export FABLE_ROOT=${W%/} FABLE_REPO=${W%/}; rm -rf ${K:?}/pre; mkdir -p $K/pre/own_head $K/pre/kit
git apply --whitespace=nowarn $K/edits.patch || exit 1
R=$(python3 -c "import sys;sys.path.insert(0,'$K');from src import *;print(*LEAF)"); par() { python3 -c "import sys;sys.path.insert(0,'$K');from src import *;print(PAR.get('$1','$1'))"; }
printf 'thin\tparent\n' > $K/pre/kit/OPTION_S.tsv
for a in $R; do p=$(par $a); d=$K/pre/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; cp $K/o/$p.obj $d/$a.obj; cp $K/o/h_$a.obj $K/pre/own_head/$a.obj; [ $p = $a ] || printf '%s\t%s\n' $a $p >> $K/pre/kit/OPTION_S.tsv
  leaf=$(grep -h '^// Leaf:' rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1 | awk '{print $3}'); python3 -I -B $B/pk_all/pk_all.py $K/o/$p.obj $a "--leaf=$leaf" --tsv | awk -F'\t' -v a=$a '/^#/{next}{n[$1]++; if($1=="NEQ")print a,$0}END{for(k in n)printf "%s copies %s %d  ",a,k,n[k]; print ""}'; done
cp $K/SELF.tsv $K/pre/kit/SELF_SYMBOLS.tsv
(echo staged_path; grep '^+++ b/' $K/edits.patch | cut -c7-) > $K/pre/kit/FILES.tsv
(cd $K; python3 -c "from src import *;print(*[a+chr(9)+l for a,l in LEAF.items()],sep=chr(10))") > $K/pre/leaf.tsv; python3 $KEEP/aligncheck.py $K/o $K/pre/leaf.tsv $(cd $K; python3 -c "from src import *;print(*[a+chr(58)+p for a,p in PAR.items()])") | grep -v " ok$"
nice -n 10 python3 $B/coordinator/kit/strongdef_check.py $K/pre/kit $K/pre $R 2>&1 | tail -25; echo "strongdef rc ${PIPESTATUS[0]}"
git apply -R --whitespace=nowarn $K/edits.patch; git status --short | head -3
