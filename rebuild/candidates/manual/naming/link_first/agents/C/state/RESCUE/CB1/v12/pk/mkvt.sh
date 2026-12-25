#!/bin/bash
# mkvt.sh: $D/vtree = links to W with the kit's own names (ren.tsv: addr old new) and the table names (tabs.tsv: name addr) in the bindings
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/pk; V=$D/vtree
for f in $W/* ; do ln -sfn $f $V/$(basename $f) 2>/dev/null; done; rm -rf "${V:?}/rebuild"; mkdir -p $V/rebuild/oracles
for f in $W/rebuild/*; do [ $(basename $f) = oracles ] || ln -sfn $f $V/rebuild/$(basename $f); done
for f in $W/rebuild/oracles/*; do ln -sfn $f $V/rebuild/oracles/$(basename $f); done
rm -f $V/rebuild/oracles/{reloc_bindings,self_symbols}.tsv
git -C $W show HEAD:rebuild/oracles/reloc_bindings.tsv > $V/rebuild/oracles/reloc_bindings.tsv; git -C $W show HEAD:rebuild/oracles/self_symbols.tsv > $V/rebuild/oracles/self_symbols.tsv
python3 - $V $D <<'P'
import sys,os
V,D=sys.argv[1:]; R=[l.rstrip('\n').split('\t') for l in open(D+'/ren.tsv') if l.strip()]
p=V+'/rebuild/oracles/self_symbols.tsv'; L=open(p).read().split('\n'); o=[]; new={r[0]:r[2] for r in R}
for l in L:
    q=l.split('\t')
    if q[0] in new: continue
    o.append(l)
o=[x for x in o if x]+['%s\t%s\tMATCH\t%s'%(a,n,n) for a,n in new.items()]; open(p,'w').write('\n'.join(o)+'\n')
p=V+'/rebuild/oracles/reloc_bindings.tsv'; L=open(p).read().split('\n'); T=[l.rstrip('\n').split('\t') for l in open(D+'/tabs.tsv') if l.strip()]
o=[l for l in L if l]+['%s\t%s\t%s'%(n,a,'00000000') for a,n in new.items()]+['%s\t%s\t00000000'%(n,a) for n,a in T]; open(p,'w').write('\n'.join(o)+'\n')
P
