#!/bin/bash
# try.sh SRC ADDR [extra flags] : grade one source (one.py) in the experiment tree $S/p9_b4/x (FABLE_ROOT); prints grade line
source /opt/fable_lane/p9_b4.env; export FABLE_ROOT=$S/p9_b4/${XT:-x2}
src=$(realpath $1); a=$2; shift 2; w=$S/p9_b4/try/$(basename $src .cpp)_$a; rm -rf $w; mkdir -p $w; cd $FABLE_ROOT
FL=$(tr -d "\r" < $src | sed -n "s#^//[[:space:]]*Flags:[[:space:]]*##p" | head -1)   # the row's own cl flags
timeout -k 5 120 nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w $FL "$@" > $w/out 2>&1
grep -q "^// *Leaf:" $src || echo "WARNING: no Leaf line: the LARGEST function was graded, not necessarily yours. Add: // Leaf: <decorated symbol>"
grep -m1 '^grade\|rror' $w/out | cut -c1-200; grep -c 'NEQ' $w/out | sed 's/^/NEQ lines: /'; echo "obj: $w/$a.obj"
