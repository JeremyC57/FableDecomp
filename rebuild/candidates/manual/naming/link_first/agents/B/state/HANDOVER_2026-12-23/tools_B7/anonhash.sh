#!/bin/bash
# anonhash.sh ADDR.. : the ?A0x hash that a row's file gets when it is compiled in place in wt2 (the builder's path). Reads the tree, writes only p9_b7/clerr
source LANEROOT/p9_b7/env2; cd $W; for a in "$@"; do f=$(ls rebuild/src/compiled/*/*/*_$a.cpp); FABLE_ROOT=$W python3 - $f $a <<'P'
import sys,os,re
sys.path[:0]=['tools/decomp_pipeline']; import verify_and_land as V
e=V.env(); F=V.BASE_FLAGS; o='LANEROOT/p9_b7/clerr/h_%s.obj'%sys.argv[2]; r=V.cl(['/nologo','/c']+F+V.row_defines(F)+['/Fo'+o,os.getcwd()+'/'+sys.argv[1]],e)
print(sys.argv[2],sorted(set(re.findall(rb'A0x[0-9a-f]{8}',open(o,'rb').read()))))
P
done
