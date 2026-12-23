#!/bin/bash
# tryw.sh SRC ADDR : grade one wave 2 source in wt3 (current FullDecomp + B_STRONG_HDR_1 headers); one line: address grade NEQ-count
source /opt/fable_lane/p9_b6/env3; src=$(realpath $1); a=$2; w=$S/p9_b6/w2/try/$a; rm -rf $w; mkdir -p $w; cd $W
FL=$(tr -d "\r" < $src | sed -n "s#^//[[:space:]]*Flags:[[:space:]]*##p" | head -1)
timeout -k 5 150 nice -n 10 python3 -I -B $LT/pk_all/one.py $src $a $w $FL > $w/out 2>&1; rc=$?
echo "$a rc$rc $(grep -m1 '^grade' $w/out | cut -c1-90) NEQ=$(grep -c '^ *NEQ' $w/out) $(grep -q '^// *Leaf:' $src || echo NOLEAF)"
