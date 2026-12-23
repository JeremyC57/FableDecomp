#!/usr/bin/env python3
"""reccmp.py <a> <b>: two input recordings compared at the frames both hold: world checksum, seed, camera"""
import struct,sys
def rd(f):
    d=open(f,'rb').read(); p=12; R={}
    while p+40<=len(d):
        c,ts,a,b,e,i,mx,my,jx,jy=struct.unpack_from('<iiIIiIffff',d,p); p+=40+52*c
        if p>len(d): break
        R[ts]=(a,b,e)
    return R
A,B=rd(sys.argv[1]),rd(sys.argv[2]); print('frames a',len(A),min(A),max(A),'b',len(B),min(B),max(B)); C=sorted(set(A)&set(B)); print('common',len(C))
for k,nm in enumerate(('world','seed','camera')):
    bad=[t for t in C if A[t][k]!=B[t][k]]; print(nm,'equal',len(C)-len(bad),'different',len(bad),bad[:4],[(hex(A[t][k]),hex(B[t][k])) for t in bad[:3]])
