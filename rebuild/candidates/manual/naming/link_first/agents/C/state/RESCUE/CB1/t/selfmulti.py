"""selfmulti.py KIT: adds to codex_review/kits/KIT/SELF_MULTI_OK.tsv the rows that take a self line under a name that their unwind rows carry at HEAD already
(the parent had no self line; the builder writes lines only for names that change)"""
import os,re,glob
import sys
L=os.environ['L']; K=sys.argv[1]; D=os.environ['KITS']+'/'+K; W=os.environ['W']; S={}; R={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S.setdefault(q[1],set()).add(q[0]); R[q[0]]=q[1]
f=D+'/SELF_MULTI_OK.tsv'; t=open(f).read() if os.path.exists(f) else 'symbol\taddress\treason\n'; have={tuple(l.split('\t')[:2]) for l in t.split('\n')}; add=[]
for l in open(L+'/k/%s/HAND.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)<4 or q[0]!=q[3] or q[0] in S.get(q[2],()): continue
    o=sorted(S.get(q[2],set())-{q[0]}); u=[x for x in o if x.startswith('01')]
    if not o: continue
    if u!=o: print('LOOK',q[0],q[2],o); continue
    for x in [q[0]]+u:
        if (q[2],x) not in have: add.append('%s\t%s\tPLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x%s; its name does not change, the row had no line in self_symbols.tsv at HEAD.'%(q[2],x,q[0].upper()))
if add: open(f,'w').write(t.rstrip('\n')+'\n'+'\n'.join(add)+'\n')
print(K,'SELF_MULTI_OK lines added',len(add))
