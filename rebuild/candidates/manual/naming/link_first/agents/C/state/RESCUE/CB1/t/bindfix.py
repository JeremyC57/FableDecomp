#!/usr/bin/env python3
"""bindfix.py KIT [write]: a HAND line with target '-' whose row binds the old name at one address (census pairs of HEAD, head_pairs.json) needs that address:
else respell_batch.py counts the row as a binder of the old name that stays (TABLE_CHANGES 'rewitness', pre-check 'RESIDUAL'). The new name is the name that the address
has after the kit (its own HAND self line in this or an earlier kit of base.lst), and must be the line's; a line that says another name is given the address's name."""
import json,os,sys,glob
L=os.environ['L']; K=sys.argv[1]; wr=sys.argv[2:]==['write']
P=json.load(open(max(glob.glob(L+'/out/*/_work/head_pairs.json')+glob.glob(L+'/pm/head_pairs.json'),key=os.path.getmtime)))['pairs']
rd=lambda k:[l.rstrip('\n').split('\t') for l in open(L+'/k/%s/HAND.tsv'%k) if l.strip()]
base=open(L+'/k/%s/base.lst'%K).read().split() if os.path.exists(L+'/k/%s/base.lst'%K) else []
name={}
for k in base+[K]:
    for q in rd(k):
        if len(q)>3 and q[3]==q[0] and (q[1]==P.get(q[0]+'#self') or q[0] in name and q[1]==name[q[0]]): name[q[0]]=q[2]
later={}
for k in 'C_PKLISTS_1 C_PKTABLES_2 C_PKLISTS_2 C_PKTABLES_3 C_BANKREC_1 C_PKTABLES_5 C_PKLISTS_3 C_SALTABS_1'.split():
    if k in base+[K] or k==K or not os.path.exists(L+'/k/%s/HAND.tsv'%k): continue
    for q in rd(k):
        if len(q)>3 and q[3]==q[0] and q[1]==P.get(q[0]+'#self'): later[q[0]]=(k,q[2])
H=rd(K); out=[]; n=ch=0; seen=set()
for q in H:
    if len(q)>3 and q[3]=='-':
        T={b for a,b in map(tuple,P.get(q[0],[])) if a==q[1]}
        if len(T)>1: print('TWO TARGETS',q,T)
        elif T:
            t=T.pop(); nn=name.get(t) or P.get(t+'#self')
            if not nn: print('NO NAME',q,t); out.append(q); continue
            if t not in name and q[2]!=nn:
                print('KEEP',q[0],t,q[2][:80],'home at HEAD',nn[:50],'later',later.get(t)); nn=q[2]
            if nn!=q[2]:
                ch+=1; print('NAME',q[0],t,q[2][:90],'->',nn[:90])
            q=[q[0],q[1],nn,t]+q[4:]; n+=1
    k=tuple(q)
    if k in seen: continue
    seen.add(k); out.append(q)
old={}
for q in out:
    if len(q)>3: old.setdefault((q[0],q[1]),set()).add(q[2])
for k,v in old.items():
    if len(v)>1: print('TWO NEW NAMES',k,v)
print('%s: %d lines get their address, %d another name'%(K,n,ch))
if wr and n:
    p=L+'/k/%s/HAND.tsv'%K; open(L+'/pm/%s.HAND.bf'%K,'w').write(open(p).read()); open(p,'w').write('\n'.join('\t'.join(q) for q in out)+'\n')
