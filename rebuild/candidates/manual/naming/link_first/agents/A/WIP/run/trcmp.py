#!/usr/bin/env python3
"""trcmp.py <a.tsv> <b.tsv>: two hero traces compared at the frames both hold"""
import sys
def rd(f):
    R={}
    for l in open(f):
        w=l.rstrip('\n').split('\t')
        if len(w)==6: R[(int(w[0]),int(w[2]))]=tuple(map(float,w[3:]))
    return R
A,B=rd(sys.argv[1]),rd(sys.argv[2])
for d in sorted({k[1] for k in A}&{k[1] for k in B}):
    C=sorted(k for k in set(A)&set(B) if k[1]==d); D=[(max(abs(x-y) for x,y in zip(A[k],B[k])),k[0]) for k in C]
    if not C: continue
    first=next((f for e,f in D if e>0),None); print('def',d,'frames',C[0][0],'to',C[-1][0],'common',len(C),'equal',sum(e==0 for e,_ in D),'largest difference %.4f at %d'%max(D),'first different',first)
    for q in (C[0],C[len(C)//2],C[-1]): print('  ',q[0],A[q],B[q])
