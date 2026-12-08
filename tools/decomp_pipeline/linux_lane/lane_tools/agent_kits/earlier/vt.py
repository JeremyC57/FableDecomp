#!/usr/bin/env python3
# vt.py <vtable hex> <n>: retail vftable slots -> target, bound/landed names (first two)
import sys,os,struct,glob,re
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; exe=os.environ["FABLE_EXE"]
d=open(exe,"rb").read(); e=struct.unpack_from("<I",d,0x3c)[0]; ns=struct.unpack_from("<H",d,e+6)[0]; oh=struct.unpack_from("<H",d,e+20)[0]
secs=[struct.unpack_from("<8sIIII",d,e+24+oh+i*40) for i in range(ns)]
def rd(va):
    rva=va-0x400000
    for n,vs,va2,rs,ro in secs:
        if va2<=rva<va2+max(vs,rs): return struct.unpack_from("<I",d,ro+rva-va2)[0]
b={}
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    p=l.rstrip("\n").split("\t")
    if len(p)>1: b.setdefault(p[1],[]).append(p[0])
cat={}
for l in open(W+"/rebuild/oracles/auto-re-candidates.tsv"):
    p=l.split("\t"); cat[p[0]]=p[1] if len(p)>1 else ""
v=int(sys.argv[1],16)
for i in range(int(sys.argv[2])):
    t="%08x"%rd(v+4*i); print(i,t,cat.get(t,"-")[:60],"|"," ".join(sorted(set(b.get(t,[])))[:2])[:150])
