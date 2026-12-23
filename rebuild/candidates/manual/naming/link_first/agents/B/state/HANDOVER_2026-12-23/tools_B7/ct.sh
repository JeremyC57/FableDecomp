#!/bin/bash
# ct.sh KDIR.. : gate step 4c (calltargets.py) on the trial objects KDIR/no, the kit's new selfs and binders on top, before a build
B=LANEROOT/p9_b7; source $B/env2
for k in "$@"; do D=$B/ctw/$k; mkdir -p $D; tr -s ' ' '\n' < $B/$k/A.txt | grep . | sort -u > $D/rows.txt
python3 - $B/$k/HAND.tsv $D <<'P'
import sys
L=[l.split('\t') for l in open(sys.argv[1]).read().split('\n')[1:] if l]
open(sys.argv[2]+'/SELF_SYMBOLS.tsv','w').write(''.join('%s\t%s\tRELOCATION_MATCH\t%s\n'%(q[0],q[2],q[2]) for q in L if q[0]==q[3]))
P
echo "== $k"; nice -n 19 python3 -I $W/$LT/coordinator/kit/calltargets.py $D $B/$k/no --root $W > $D/out.txt 2>&1; grep "BAD" $D/out.txt | cut -c1-260; tail -1 $D/out.txt | cut -c1-200; done
