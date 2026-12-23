#!/usr/bin/env python3
"""walkcmp.py <recording.txt> <play.txt>: the hero's place per frame, counted from the last common turning point"""
import sys,re,math
def rd(f):
    R=[];last=None;t0=[]
    for l in open(f):
        w=l.rstrip('\n').split('\t')
        if len(w)<4: continue
        k=(w[2],w[3]); s=int(w[0])
        if last is not None and k!=last: t0.append(s)
        last=k; h=next((x for x in w[5:] if x.startswith('6ba ')),None)
        if h: R.append((s,)+tuple(map(float,h.split()[1:4])))
    return R,t0
(A,a),(B,b)=rd(sys.argv[1]),rd(sys.argv[2]); n=min(len(a),len(b)); print('turning points',a,b)
ta,tb=a[n-1],b[n-1]; X={s-ta:p for s,*p in A if s>=ta}; Y={s-tb:p for s,*p in B if s>=tb}; C=sorted(set(X)&set(Y)); D=[(k,max(abs(p-q) for p,q in zip(X[k],Y[k]))) for k in C]
print('frames compared',len(C),'equal',sum(d==0 for _,d in D),'first different',next((k for k,d in D if d>0),None),'largest %.4f'%max((d for _,d in D),default=0))
for k,d in D[::max(1,len(D)//10)]: print('  +%d'%k,X[k],Y[k],'%.4f'%d)
