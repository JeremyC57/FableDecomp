# unitry.sh UNIT.cpp OUTDIR "FLAGS" ADDR:LEAFLINE.. : compile one unit text for several rows (its // Leaf: line per row from k65/thin) in wt3 and grade each
cd LANEROOT/p9_b6; source env3; U=$1; O=$PWD/$2; F=$3; shift 3; mkdir -p $O; one(){ a=$1; w=$O/$a; rm -rf $w; mkdir -p $w; { grep -m1 "^// Leaf:" k65/thin/$a.cpp; cat $U; } > $w/$a.cpp; (cd wt3; timeout -k 5 150 nice -n 12 python3 -I -B $LT/pk_all/one.py $w/$a.cpp $a $w $F > $w/out 2>&1); echo "$a $(grep -m1 ^grade $w/out | cut -c1-120) NEQ=$(grep -c 'NEQ  ' $w/out)"; }
for a in "$@"; do one $a; done
