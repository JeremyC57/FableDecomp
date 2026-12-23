#!/usr/bin/env python3
"""thcmp.py <a.pkl> <b.pkl>: the parts of the things' checksums (type +0x10, def index +0x8c, player +0x90) counted in both worlds"""
import pickle,sys,struct
from collections import Counter
def k(b): return (b[0x10],struct.unpack_from('<H',b,0x8c)[0],struct.unpack_from('<b',b,0x90)[0],b[0x91]&1,struct.unpack_from('<I',b,0x60)[0]!=0)
A,B=[pickle.load(open(f,'rb')) for f in sys.argv[1:3]]; X,Y=Counter(k(b) for _,b in A),Counter(k(b) for _,b in B)
print('things',len(A),len(B)); 
for n,d in (('only/more in a',X-Y),('only/more in b',Y-X)):
    print(n,sum(d.values())); [print('  type %3d def %5d player %d dead %d physics %s x%d'%(*q,c)) for q,c in sorted(d.items())[:25]]
