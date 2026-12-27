#!/bin/bash
# rowcheck.sh LISTFILE NAME : like lcheck.sh, for any landed rows (present text of wt_coord)
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; export S W=$S/wt_coord FABLE_ROOT=$S/wt_coord L=$S/research/gs CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t; cd $W; K=$2; O=$L/$K; mkdir -p $O; export K
grep -oE '^[0-9a-f]{8}' $1 | sort -u > $O.txt
python3 - <<'P'
import os
S,K=os.environ['S'],os.environ['K']; import lib
from concurrent.futures import ThreadPoolExecutor
G=S+'/research/gs/'; A=open(G+K+'.txt').read().split(); lib.cat()
with ThreadPoolExecutor(2) as x: r=list(x.map(lambda a:(a,lib.cc(lib.src(a),G+K+'/%s.obj'%a,lib.flags(a))[0]),A))
print(K,'rows',len(A),'not compiled',[a for a,c in r if c])
P
python3 $L/uc_count.py $O $O.txt > $O.out; R=$?; grep -q '^READ ALL' $O.out || echo INCOMPLETE; echo "exit $R equal used $(grep -c '^EQUAL.* USED$' $O.out), used and different $(grep -c 'USED by' $O.out), with unnamed names $(grep 'USED by' $O.out | grep -c A0x)"; rm -rf $O
