# nh.sh KDIR OUT : compile thin/ sources (n) and FullDecomp's sources (h, from wt_b6's ref) in wt3 with catalog flags (CATEDITS.tsv CompilerFlags for n) -> OUT/{n,h}/ADDR.obj, OUT/grades
cd LANEROOT/p9_b6; source env3; K=$1; O=$PWD/$2; mkdir -p $O/n $O/h $O/w; : > $O/grades
flags(){ tr ' ' '\n' | grep -v "^/O2$\|^/Oy$\|^/W3$" | tr '\n' ' '; }
for f in $K/thin/*.cpp; do a=$(basename $f .cpp); fl=$(sed -n "/Address = '$a'/,/}/p" wt3/rebuild/build_candidates.ps1 | sed -n "s/.*CompilerFlags = '\(.*\)'.*/\1/p"); nf=$(awk -F'\t' -v a=$a '$1==a&&$2=="CompilerFlags"{print $4}' $K/CATEDITS.tsv 2>/dev/null); [ -n "$nf" ] || nf=$fl
h=$(ls wt3/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); h0=$PWD/$h; [ -f $K/src0/$a.cpp ] && h0=$PWD/$K/src0/$a.cpp
for d in n h; do [ $d = n ] && { s=$PWD/$f; x=$nf; } || { s=$h0; x=$fl; }; w=$O/w/$d$a; rm -rf $w; mkdir -p $w; (cd wt3; timeout -k 5 150 nice -n 12 python3 -I -B $LT/pk_all/one.py $s $a $w $(echo "$x" | flags) > $w/out 2>&1); cp $(ls $w/*.obj | head -1) $O/$d/$a.obj; echo "$d $a $(grep -m1 ^grade $w/out | cut -c1-120) NEQ=$(grep -c 'NEQ  ' $w/out)" >> $O/grades; done; done
