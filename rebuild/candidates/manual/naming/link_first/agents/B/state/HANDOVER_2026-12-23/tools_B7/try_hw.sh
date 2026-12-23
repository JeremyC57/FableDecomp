#!/bin/bash
# try.sh KDIR ADDR SRC : grade SRC as row ADDR (its // Flags: line), list NEQ copies and the interesting sizes
source LANEROOT/p9_b7/env2; export FABLE_ROOT=LANEROOT/p9_b7/hw; cd LANEROOT/p9_b7/hw; G=$1/g/$2; mkdir -p $G; n=$(basename $(ls rebuild/src/compiled/*/*/*_$2.cpp)); cp $3 $G/$n; fl=$(sed -n "s#^// Flags:[[:space:]]*##p" $3|head -1); rm -f $G/$2.obj
timeout -k 5 110 nice -n 10 python3 -I -B $LT/pk_all/one.py $G/$n $2 $G $fl > $G/out 2>&1; echo "== $2 $(basename $3) | $(head -1 $G/out)"; grep "NEQ " $G/out | grep -v "^NEQ" | cut -c1-170; exit 0
