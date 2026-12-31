#!/usr/bin/env python3
# edrows.py KIT...: rows of a kit (KIT.tsv owner_rows of k/KIT + model.tsv) that stand on ED1/ED2/ED4 of p7_inflight
import os,sys,re
S=os.environ['S']; L=S+'/lanes/CB1'; E={}
for n in ('ED1','ED2','ED4'):
    p=S+'/p7_inflight/%s.txt'%n
    if os.path.exists(p): E[n]=set(re.findall(r'(?<![0-9a-f])[0-9a-f]{8}(?![0-9a-f])',open(p).read().lower()))
    else: print('no list',n)
for k in sys.argv[1:]:
    R=set()
    for f in ('KIT.tsv','model.tsv'):
        p=L+'/k/%s/%s'%(k,f)
        if os.path.exists(p):
            for l in open(p):
                q=l.rstrip('\n').split('\t'); R|=set(re.findall(r'\b[0-9a-f]{8}\b',q[6] if f=='KIT.tsv' and len(q)>6 else q[0]))
    p=S+'/codex_review/kits/%s/rows.txt'%k
    if os.path.exists(p): R|=set(re.findall(r'\b[0-9a-f]{8}\b',open(p).read()))
    print(k,len(R),'rows;',' '.join('%s: %s'%(n,' '.join(sorted(R&s)) or '-') for n,s in E.items()))
