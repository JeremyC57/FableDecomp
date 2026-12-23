import csv,collections,re,subprocess
S='/opt/fable_lane';K=S+'/p9_b4/k10';R=S+'/p9_b4/w2/'
L=[l.rstrip('\n').split('\t') for l in open(K+'/leaves.tsv')]; new={a:s for a,g,s in L}; grp={a:g for a,g,s in L}
self_={}
for l in open(R+'rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t'); self_[q[0]]=q[1]
tb=collections.defaultdict(list)
for l in open(R+'rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: tb[q[1]].append((q[0],q[2] if len(q)>2 else ''))
import glob
b=collections.defaultdict(set)
for f in glob.glob(S+'/sr/SR[123]/bind.tsv')+[S+'/p9_b4/bind.tsv']:
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        for a in new:
            if a in q: b[a].add(tuple(q[:6]))
hid=collections.defaultdict(list)
for f in ('HIDDEN.tsv','RIGHT_COPIES.tsv'):
    for l in open(S+'/sr/'+f):
        q=l.rstrip('\n').split('\t')
        if q[0] in new: hid[q[0]].append((f[:6],q[2:5]))
for a in new:
    ch='KEEP' if self_.get(a)==new[a] else 'CHANGE'
    print(a,grp[a],ch,'self',self_.get(a,'-')[:90]); 
    for s,w in tb[a]: print('    table',w,'RIGHT' if s==new[a] else 'WRONG',s[:120])
    for q in sorted(b[a]): print('    bind',[x[:60] for x in q])
    for q in hid[a]: print('    ',q[0],[str(x)[:70] for x in q[1]])
