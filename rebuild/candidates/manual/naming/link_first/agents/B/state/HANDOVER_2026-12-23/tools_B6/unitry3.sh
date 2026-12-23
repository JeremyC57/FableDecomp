# unitry3.sh UNIT.cpp OUT "FLAGS" ADDR LEAF [ADDR LEAF ..] : grade several addresses from one unit text (leaf per address), wt3
cd LANEROOT/p9_b6; source env3; U=$1; O=$PWD/$2; FL=$3; shift 3; mkdir -p $O
while [ $# -gt 1 ]; do a=$1; w=$O/$a; rm -rf $w; mkdir -p $w; { echo "// $a"; echo "// Leaf: $2"; grep -v "^// Leaf:" $U; } > $w/$a.cpp; (cd wt3; timeout -k 5 150 nice -n 12 python3 -I -B $LT/pk_all/one.py $w/$a.cpp $a $w $FL > $w/out 2>&1); echo "$a $(head -1 $w/out) NEQ=$(grep -c '^ *NEQ ' $w/out)"; shift 2; done
