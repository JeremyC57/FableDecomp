# pbw.py: landed names spelt with unsigned short where a PDB name has native wchar_t; callers from the census cache (all landed rows). Writes k/PBW.tsv (address, landed, pdb, sets) and k/PBW_callers.tsv (address, caller, name)
import glob
import lib
from lib import *
pdb('x'); N={}
for k,v in lib._p.items():
    for n in v:
        if '_W' in n and n.startswith('?'): N.setdefault(n.replace('_W','G'),{}).setdefault(n,[]).append(k)
sel={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>1: sel.setdefault(q[1],set()).add(q[0])
bind={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>1: bind.setdefault(q[0],set()).add(q[1])
hit={}
for n in set(sel)|set(bind):
    if n in N and not pdb(n):
        for a in sel.get(n,set())|bind.get(n,set()): hit.setdefault(a,set()).add(n)
call=collections.defaultdict(set)
for a in cat():
    p=pairs(a)
    if not p: continue
    for s,t in p[2]:
        if t in hit and s in hit[t]: call[(t,s)].add(a)
o=open(L+'/k/PBW.tsv','w'); o.write('address\tlanded\tpdb\tsets\tcallers\tself\n')
c=open(L+'/k/PBW_callers.tsv','w')
for a in sorted(hit):
    for n in sorted(hit[a]):
        k=call[(a,n)]
        o.write('\t'.join((a,n,' '.join(N[n]),','.join(sorted({x for v in N[n].values() for x in v})),str(len(k)),'y' if a in sel.get(n,()) else 'n'))+'\n')
        for x in sorted(k): c.write('%s\t%s\t%s\n'%(a,x,n))
print(len(hit),'addresses',sum(len(v) for v in hit.values()),'names; caller rows',len({x for k in call.values() for x in k}))
