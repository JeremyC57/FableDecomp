import pickle,os,collections,re,csv
S=os.environ['S']; R=S+'/research/RS2/work/'
d=pickle.load(open(R+'db.pkl','rb')); (vt,pn)=pickle.load(open(R+'pdbvt.pkl','rb')); T=d['tables']; slf=d['self']
c=collections.Counter(); ex=collections.defaultdict(list); land=collections.Counter(); lx=collections.defaultdict(set); mm=collections.defaultdict(set)
E=lambda n:n and n.replace('??_E','??_G')
for t,x in T.items():
    f=vt['FableWin'].get(t); r=vt['Ego_r'].get(t)
    if x['retail'] is None: c['no retail']+=1; continue
    p=f or r
    k=('no PDB table' if not p else ('FableWin' if f else 'Ego_r only')+' '+('same length' if len(p)==len(x['retail']) else 'other length %+d'%(len(p)-len(x['retail']) )))
    c[k]+=1; ex[k].append(t)
    if p and len(p)==len(x['retail']):
        for i,a in enumerate(x['retail']):
            L=slf.get(a); ps={E(n) for n in p[i]}|({E(n) for n in r[i]} if r and len(r)==len(p) else set())
            q='no landed name' if L is None else 'equal' if E(L) in ps else 'differs'
            land[q]+=1
            if q=='differs': mm[(a,L)].add((t,i,tuple(sorted(p[i]))[:2]))
            if q=='no landed name': lx[a].add((t,i,tuple(sorted(p[i]))[:2]))
for k,v in c.most_common(60): print(v,k,ex[k][:3])
print(land,len(mm),'rows differ;',len(lx),'no name')
for (a,L),v in sorted(mm.items(),key=lambda z:-len(z[1]))[:60]: print(len(v),a,L,collections.Counter(z[2] for z in v).most_common(2))
print(list(lx.items())[:10])
