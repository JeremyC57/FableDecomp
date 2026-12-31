#!/bin/bash
# draftnames.sh FOLDER: usedcopies.py on the objects of a draft folder (oracles = kt head + handrun.out), before mkkit; same view as kitname.sh
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/${1:?}; H=$(ls -d $L/v12/one03/kt/head_*); V=$(mktemp -d $S/cb1tmp/dn_$1.XXXX); mkdir -p $V/rebuild/oracles
for f in $H/*; do [ $(basename $f) = rebuild ] || ln -s $f $V/; done; for f in $H/rebuild/*; do [ $(basename $f) = oracles ] || ln -s $f $V/rebuild/; done; cp -r $H/rebuild/oracles/* $V/rebuild/oracles/
python3 - $V $D/handrun.out <<'P'
import sys
V,H=sys.argv[1:]; Q=[l.rstrip('\n').split('\t') for l in open(H) if l[0]!='#' and l.count('\t')>2]; new={q[0]:q[2] for q in Q if q[0]==q[3]}; T={(q[2],q[3]) for q in Q if q[0]!=q[3] and q[3]!='-'}
p=V+'/rebuild/oracles/self_symbols.tsv'; o=[l for l in open(p).read().split('\n') if l and l.split('\t')[0] not in new]+['%s\t%s\tMATCH\t%s'%(a,n,n) for a,n in new.items()]; open(p,'w').write('\n'.join(o)+'\n')
p=V+'/rebuild/oracles/reloc_bindings.tsv'; o=[l for l in open(p).read().split('\n') if l and l.split('\t')[1] not in new]+['%s\t%s\t00000000'%(n,a) for a,n in new.items()]+['%s\t%s\t00000000'%x for x in sorted(T)]; open(p,'w').write('\n'.join(o)+'\n')
P
cd $S/wt_cb1; W=$V nice -n 19 python3 $L/v12/one03/t/usedcopies.py $D/obj $D/all.lst > $L/pm/usedcopies_$1.out 2>&1; echo "$1 exit $? lines $(grep -c . $L/pm/usedcopies_$1.out)"; cut -c1-330 $L/pm/usedcopies_$1.out
cd /; case "$V" in /tmp/claude-0/s/912842151751/scratchpad/cb1tmp/dn_*) rm -rf "${V:?}";; esac   # its own mktemp folder
