#!/usr/bin/env python3
"""refs.py OBJ SUBSTR : COMDATs/functions with a relocation to a symbol containing SUBSTR"""
import sys,os,struct
sys.path.insert(0,os.path.join(os.environ['W'],'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'))
from objeq_rename import coff
secs,syms=coff(sys.argv[1]); d=open(sys.argv[1],'rb').read()
nsec=struct.unpack_from('<H',d,2)[0]; opt=struct.unpack_from('<H',d,16)[0]
own={}
for i,s in syms.items():
    if s['sec']>0 and s['cls'] in (2,3) and not s['name'].startswith('.'): own.setdefault(s['sec'],[]).append((s['value'],s['name']))
for n in range(nsec):
    o=20+opt+40*n; ro=struct.unpack_from('<I',d,o+24)[0]; nr=struct.unpack_from('<H',d,o+32)[0]
    for r in range(nr):
        va,si,ty=struct.unpack_from('<IIH',d,ro+10*r); s=syms.get(si)
        if s and any(x in s['name'] for x in sys.argv[2:]):
            f=[x for x in sorted(own.get(n+1,[])) if x[0]<=va]
            print(f"{(f[-1][1] if f else '?')[:110]} +{va-(f[-1][0] if f else 0):#x} -> {s['name'][:40]}")
