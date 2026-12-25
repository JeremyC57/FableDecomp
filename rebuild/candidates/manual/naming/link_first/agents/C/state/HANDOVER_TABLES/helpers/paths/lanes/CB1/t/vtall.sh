#!/bin/bash
# vtall.sh KIT TREE ["cured by ..."]: after a build + allchecks of a libpk list kit: findtab.py + xtables.py (bindings), vtk.sh, vtaccept.py (VT_ACCEPT.tsv for the STOP6 rows), vtk.sh write (logs), vthead.sh (gate step 6 again). Log $L/vtall_KIT.log
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; T=${2:?}; O=$L/out/$N/_work/obj; exec > $L/vtall_$N.log 2>&1
( export W=$T FABLE_ROOT=$T FABLE_REPO=$T; python3 $L/t/findtab.py $N $O > $L/v12/$N.tables; cat $L/v12/$N.tables; python3 $L/t/xtables.py $N $L/v12/$N.tables )
TREE=$T bash $L/t/vtk.sh $N $O > $L/v12/vtk1_$N.log 2>&1; tail -n1 $L/v12/vtk1_$N.log; CURE="${3:-open work}" python3 $L/t/vtaccept.py $N $L/$N.step56.log
TREE=$T bash $L/t/vthead.sh $N > $L/v12/vth1_$N.log 2>&1; CURE="${3:-open work}" python3 $L/t/vtaccept.py $N $L/v12/vth1_$N.log   # all rows with a class table, unwind rows too
TREE=$T bash $L/t/vtk.sh $N $O write > $L/v12/vtk2_$N.log 2>&1; TREE=$T bash $L/t/vthead.sh $N; python3 - $N <<'P'
# the new tables enter the tracker as "- -> agree_unverified": add them to EXPECTED_MOVES.tsv
import os,sys
N=sys.argv[1]; f=os.environ['KITS']+'/'+N+'/EXPECTED_MOVES.tsv'; q=open(f).read().splitlines(); have={l.split('\t')[0] for l in q}
a=[l.rstrip('\n').split('\t')[1] for l in open(os.environ['L']+'/v12/'+N+'.tables')]; new=[x+'\t-\tagree_unverified' for x in a if x not in have]
open(f,'w').write('\n'.join([q[0]]+sorted(q[1:]+new))+'\n'); print('EXPECTED_MOVES +',len(new))
P
python3 $L/t/vttable.py $N; echo VTALL END
