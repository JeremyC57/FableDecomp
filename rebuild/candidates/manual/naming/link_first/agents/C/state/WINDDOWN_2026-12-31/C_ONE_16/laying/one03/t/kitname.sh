#!/bin/bash
# kitname.sh KIT LST: before a build: used differing copies in the trial objects (kt/obj/KIT/ROW.n.obj) that carry a name the kit gives; oracles = head export + HAND.tsv
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; LST=${2:?}; T=$L/v12/one03/kt; H=$(ls -d $T/head_*); V=$T/vn_$N; rm -rf "${T:?}/vn_${N:?}"; mkdir -p $V/rebuild/oracles $V/flat
for f in $H/*; do [ $(basename $f) = rebuild ] || ln -s $f $V/; done; for f in $H/rebuild/*; do [ $(basename $f) = oracles ] || ln -s $f $V/rebuild/; done; cp -r $H/rebuild/oracles/* $V/rebuild/oracles/
python3 - $V $L/k/$N/HAND.tsv <<'P'
import sys
V,H=sys.argv[1:]; Q=[l.rstrip('\n').split('\t') for l in open(H)][1:]; new={q[0]:q[2] for q in Q if q[0]==q[3]}; T={(q[2],q[3]) for q in Q if q[0]!=q[3] and q[3]!='-'}
p=V+'/rebuild/oracles/self_symbols.tsv'; o=[l for l in open(p).read().split('\n') if l and l.split('\t')[0] not in new]+['%s\t%s\tMATCH\t%s'%(a,n,n) for a,n in new.items()]; open(p,'w').write('\n'.join(o)+'\n')
p=V+'/rebuild/oracles/reloc_bindings.tsv'; o=[l for l in open(p).read().split('\n') if l and l.split('\t')[1] not in new]+['%s\t%s\t00000000'%(n,a) for a,n in new.items()]+['%s\t%s\t00000000'%x for x in sorted(T)]; open(p,'w').write('\n'.join(o)+'\n')
P
for a in $(cat $LST); do ln -s $T/obj/$N/$a.n.obj $V/flat/$a.obj; done
cd $W; W=$V nice -n 19 python3 $L/v12/one03/t/usedcopies.py $V/flat $LST > $L/$N.usedcopies.trial.log 2>&1; python3 $L/v12/one03/t/kitname_copies.py $L/k/$N/HAND.tsv $L/$N.usedcopies.trial.log; rm -rf "${T:?}/vn_${N:?}"
