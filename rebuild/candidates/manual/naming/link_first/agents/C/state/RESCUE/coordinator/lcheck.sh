#!/bin/bash
# lcheck.sh KIT : compiles the rows of a landed kit from the present text (wt_coord) and reads every copy with a home against Fable.exe
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; export LEAFHOMES=$S/research/gs/leafhomes_new.tsv S W=$S/wt_coord FABLE_ROOT=$S/wt_coord L=$S/research/gs CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t; cd $W; K=$1; O=$L/$K; mkdir -p $O; export K
grep -oE '^[0-9a-f]{8}' rebuild/candidates/manual/naming/link_first/agents/C/kits/$K/rows.txt | sort -u > $O.txt
python3 - <<'P'
import os
S,K=os.environ['S'],os.environ['K']; import lib
from concurrent.futures import ThreadPoolExecutor
G=S+'/research/gs/'; A=open(G+K+'.txt').read().split(); lib.cat()
with ThreadPoolExecutor(3) as x: r=list(x.map(lambda a:(a,lib.cc(lib.src(a),G+K+'/%s.obj'%a,lib.flags(a))[0]),A))
print(K,'rows',len(A),'not compiled',[a for a,c in r if c])
P
python3 $L/uc_count.py $O $O.txt > $O.out; R=$?; grep -q '^READ ALL' $O.out || echo 'INCOMPLETE: the reader broke off, the numbers below say nothing'; echo "exit $R equal used $(grep -c '^EQUAL.* USED$' $O.out), equal unused $(grep -c '^EQUAL.* unused$' $O.out), used and different: $(grep -c 'USED by' $O.out)"; grep "USED by" $O.out | cut -c1-260; rm -rf $O
