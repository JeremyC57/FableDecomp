#!/usr/bin/env python3
"""comdatx.py OBJ... : code COMDATs defined in more than one of the objects; prints IDENTICAL / DIFFERENT (bytes or relocation names)
per symbol, with selection. Names with a per-TU anonymous namespace are skipped."""
import sys,os,collections
sys.path.insert(0,os.environ['LIBSIG']); from coff_lib import CoffObject
D=collections.defaultdict(list)
for p in sys.argv[1:]:
    o=CoffObject(open(p,'rb').read(),p)
    for cs in o.code_sections():
        key=(bytes(cs.data),tuple(sorted((r.offset,r.symbol) for r in cs.relocs)),cs.comdat)
        for off,n,s in cs.symbols:
            if '?A0x' in n or n.startswith('$'): continue
            D[n].append((os.path.basename(p),key))
for n,v in sorted(D.items()):
    if len(v)<2: continue
    ks=set(k for _,k in v)
    print('%-9s %-70s %s'%('IDENTICAL' if len(ks)==1 else 'DIFFERENT',n,' '.join('%s:%d/sel%s'%(f,len(k[0]),k[2]) for f,k in v)))
