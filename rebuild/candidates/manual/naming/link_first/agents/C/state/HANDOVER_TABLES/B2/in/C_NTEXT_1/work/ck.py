"""ck.py: the new names of callees against the names their homes have at HEAD (or in the kit)"""
import re,glob
H='SCRATCH/wt_cb3_t/rebuild/'; self={}
for l in open(H+'oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    for x in q:
        if re.fullmatch('[0-9a-f]{8}',x): self.setdefault(x,set()).update(y for y in q if y!=x)
bind={}
for l in open(H+'oracles/reloc_bindings.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t'); bind.setdefault(q[1],{}).setdefault(q[0],[]).append(q[2])
rows=set(open('../in/C_NTEXT_1/rows.txt').read().split())
for l in open('../in/C_NTEXT_1/HAND.tsv').read().split('\n')[1:]:
    if not l: continue
    r,o,n,t=l.split('\t')
    if r==t or t in rows: continue
    g=glob.glob(H+'src/compiled/%s/%s/*_%s.cpp'%(t[:2],t[2:4],t)); lf=re.findall(r'^// Leaf: *(\S+)',open(g[0],encoding='latin1').read(),re.M) if g else []
    ok=n in self.get(t,()) or n in lf
    print('OK ' if ok else 'LOOK',r,t,n[:110],'' if ok else ' | self '+' '.join(sorted(self.get(t,['-'])))[:120]+' | leaf '+' '.join(lf)[:120]+' | bound by %d'%len(bind.get(t,{}).get(n,[])))
