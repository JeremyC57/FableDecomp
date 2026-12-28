#!/bin/bash
# leafrun.sh LIST : used copies of all rows in LIST against Fable.exe, homes from Leaf lines too; 400 rows at a time, two compilers, low priority
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; export S W=$S/wt_coord FABLE_ROOT=$S/wt_coord L=$S/research/gs CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/lanes/CB1/t LEAFHOMES=$S/research/gs/leafhomes_new.tsv; cd $W
D=${2:?}; mkdir -p $D; split -l 400 -d -a 2 $1 $D/part_
for p in $D/part_[0-9][0-9]; do [ -f $p.done ] && continue; while [ $(cut -d. -f1 /proc/loadavg) -ge 12 ]; do sleep 20; done
export P=$p; mkdir -p $p.obj; nice -n 15 python3 - > $p.cc 2>&1 <<'E'
import os,lib
from concurrent.futures import ThreadPoolExecutor
P=os.environ['P']; A=open(P).read().split(); lib.cat()
with ThreadPoolExecutor(2) as x: r=list(x.map(lambda a:(a,lib.cc(lib.src(a),P+'.obj/%s.obj'%a,lib.flags(a))[0]),A))
print('not compiled',[a for a,c in r if c])
E
nice -n 15 python3 $L/uc_count.py $p.obj $p --all > $p.out 2>&1; python3 $S/research/selof.py $p.obj $p.out > $p.sel 2>&1; grep -q '^READ ALL' $p.out && touch $p.done; rm -rf "${p:?}.obj"; echo "$(date -u +%H:%M) $(basename $p) $(cat $p.cc | tail -1 | cut -c1-200) used differ $(grep -c 'USED by' $p.out)"; done; echo LEAFRUN_END
