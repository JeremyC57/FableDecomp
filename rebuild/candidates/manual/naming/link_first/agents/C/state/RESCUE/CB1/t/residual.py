#!/usr/bin/env python3
"""residual.py KIT: what the pre-check's step 1b (residual binders) would say: rows of HEAD that still bind an old name at an address after the kit. KIT rows: a HAND line or its target is
missing; rows outside: must stand in OPEN_CALLERS.tsv, a base kit, or not matter when the home keeps the name."""
import json,os,sys,collections,re
L=os.environ['L']; K=sys.argv[1]; P=json.load(open(L+'/pm/head_pairs.json'))['pairs']
rd=lambda k:[l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%k) if l.strip()]
B=collections.defaultdict(set)
for a,v in P.items():
    if '#' not in a:
        for s,t in map(tuple,v): B[(s,t)].add(a)
base=open(L+'/k/%s/base.lst'%K).read().split() if os.path.exists(L+'/k/%s/base.lst'%K) else []
for k in base:
    for q in rd(k):
        if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[3]): B[(q[1],q[3])].discard(q[0]); B[(q[2],q[3])].add(q[0])
H=[q for q in rd(K) if len(q)>3 and q[0]!='owner']; rows={q[0] for q in H}; done=collections.defaultdict(set)
for q in H:
    if re.fullmatch('[0-9a-f]{8}',q[3]) and q[1]!=q[2]: done[(q[1],q[3])].add(q[0])
oc=L+'/k/%s/kitfiles/OPEN_CALLERS.tsv'%K; op={(l.split('\t')[0],l.split('\t')[2]) for l in open(oc)} if os.path.exists(oc) else set()
n=0
for (x,t),o in sorted(done.items(),key=lambda z:z[0][1]):
    rem=B.get((x,t),set())-o
    for r in sorted(rem):
        if r in rows: print('KITROW',r,x[:100],t); n+=1
        elif (r,x) not in op: print('OUTSIDE',r,x[:100],t)
print(K,'kit rows that keep an old name:',n)
