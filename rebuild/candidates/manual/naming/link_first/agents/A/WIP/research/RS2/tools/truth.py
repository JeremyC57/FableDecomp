#!/usr/bin/env python3
"""truth.py: for every table of the input the name each slot should have. Source 1: the slot's row in retail (landed name); source 2: the same
class table in FableWin.exe / ego_r.exe (debug-only slots taken out by aligning). work/truth.pkl: {table: {'pdb': build or '', 'slots': [(address, landed, proven name or None, sets)]}}"""
import pickle,os,collections,sys,re
S=os.environ['S']; R=S+'/research/RS2/work/'
d=pickle.load(open(R+'db.pkl','rb')); (vt,pn)=pickle.load(open(R+'pdbvt.pkl','rb')); real=pickle.load(open(R+'real.pkl','rb')); T=d['tables']; slf=d['self']
E=lambda n:n and n.replace('??_E','??_G')
def align(names,ret):
    """names: per retail slot landed name; ret: per PDB slot set of names. Longest common subsequence with stand-in names allowed to pair in place"""
    n,m=len(names),len(ret)
    sc=lambda i,j: 10 if names[i] in ret[j] else (4 if names[i] and meth(names[i]) and meth(names[i]) in {meth(x) for x in ret[j]} else 1)
    D=[[0]*(m+1) for _ in range(n+1)]
    for i in range(1,n+1):
        D[i][0]=-6*i
    for i in range(1,n+1):
        for j in range(1,m+1):
            D[i][j]=max(D[i-1][j-1]+sc(i-1,j-1), D[i][j-1], D[i-1][j]-6)
    i,j,out=n,m,[None]*n
    while i>0 and j>0:
        if D[i][j]==D[i-1][j-1]+sc(i-1,j-1): out[i-1]=j-1; i-=1; j-=1
        elif D[i][j]==D[i][j-1]: j-=1
        else: i-=1
    return out
def meth(n):
    m=re.match(r'\?(\w+)@',n or ''); return m.group(1) if m else None
names=pn['FableWin']|pn['Ego_r']|pn['Ego_d']
def main():
    out={}; dropped=collections.Counter(); c=collections.Counter()
    for t,x in T.items():
        if x['retail'] is None: out[t]={'pdb':'','slots':[]}; continue
        L=[E(slf.get(a)) or ('__purecall' if a=='00bfea08' else None) for a in x['retail']]
        rt=real[t][0]; b='FableWin' if rt else ''
        sl=[]
        if b:
            p=[{E(n) for n in s} for s in vt[b][rt]]
            r=vt['Ego_r'].get(rt) if b=='FableWin' else None
            r=[{E(n) for n in s} for s in r] if r and len(r)==len(p) else None
        if b:
            m=align(L,p) if len(p)!=len(L) else list(range(len(L)))
            for j in set(range(len(p)))-set(m): dropped[(j,tuple(sorted(p[j]))[0])]+=1
            for i,j in enumerate(m):
                if j is None: sl.append((x['retail'][i],slf.get(x['retail'][i]) or L[i],None,'')); continue
                s=p[j]
                if L[i] in s or (r and L[i] in r[j]) or (L[i] and '@' in L[i] and (L[i] in names or L[i].replace('??_G','??_E') in names)): pr=L[i]
                else:
                    pr=sorted(s)[0] if b=='FableWin' or len(s)==1 else None
                    if pr and len(s)>1: pr=next((q for q in sorted(s) if q.startswith('??_G')),pr)
                sl.append((x['retail'][i],slf.get(x['retail'][i]) or L[i],pr,'+'.join(k for k in ('FableWin','Ego_r','Ego_d') if pr and (pr in pn[k] or pr.replace('??_G','??_E') in pn[k]))))
        else: sl=[(a,slf.get(a) or l,None,'') for a,l in zip(x['retail'],L)]
        out[t]={'pdb':b,'slots':sl}
        c[b or 'none']+=1
    pickle.dump(out,open(R+'truth.pkl','wb')); return out,dropped,c
if __name__=='__main__':
    out,dropped,c=main(); print(c); 
    for k,v in dropped.most_common(40): print(v,k)
    land=collections.Counter(); by=collections.defaultdict(set)
    for t,x in out.items():
        for i,(a,l,p,s) in enumerate(x['slots']):
            q='no pdb name' if not p else 'equal' if E(l)==E(p) else 'row name differs'
            land[q]+=1
            if q=='row name differs': by[a].add((l,p))
    print(land,len(by),'rows'); amb=[(a,v) for a,v in by.items() if len({p for l,p in v})>1]; print('rows with two proven names',len(amb)); print(*amb[:20],sep='\n')
