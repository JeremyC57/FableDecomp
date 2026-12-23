#!/bin/bash
# hownobj.sh KDIR : the head / new objects of KDIR/ho's rows in out/_work/obj, as the builder leaves them for its rows (their HEAD text includes no edited header); the kit's text stays in the tree
source /opt/fable_lane/p9_b6/env2; K=$1; cd $W || exit 1
for f in $K/ho/src/*.cpp; do a=$(basename $f .cpp); sp=$(git ls-files "rebuild/src/compiled/*_$a.cpp"); [ -n "$sp" ] || exit 1
 fl=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=t[t.index("Address = '%s'"%sys.argv[1]):]; b=b[:b.index('    }')]; m=re.search(r"CompilerFlags = '([^']*)'",b)
print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
)
 git show HEAD:$sp > $sp; nice -n 10 python3 -I $LT/c32x/fx/cc.py $sp $K/out/_work/obj/$a.head.obj $fl; cp $f $sp; nice -n 10 python3 -I $LT/c32x/fx/cc.py $sp $K/out/_work/obj/$a.new.obj $fl
 [ -f $K/out/_work/obj/$a.head.obj ] && [ -f $K/out/_work/obj/$a.new.obj ] || { echo "hownobj $a: no object"; exit 1; }; done
