#!/usr/bin/env python3
"""cvtypes.py LIB CLASSNAME... : CodeView (.debug$T, /Z7) class layouts from every object of a VC7.1 static library.
Prints per object: class name, size, field-list members (bases, vfptr, data members with offsets)."""
import sys, os, struct
sys.path.insert(0, os.environ['S']+'/wt_cx1/tools/decomp_pipeline/libsig')
from coff_lib import Archive
def num(b,o):
    v=struct.unpack_from('<H',b,o)[0]; o+=2
    if v<0x8000: return v,o
    sz={0x8000:('b',1),0x8001:('h',2),0x8002:('H',2),0x8003:('i',4),0x8004:('I',4),0x8009:('q',8),0x800a:('Q',8)}[v]
    return struct.unpack_from('<'+sz[0],b,o)[0],o+sz[1]
def name(b,o,st):
    if st:
        n=b[o]; return b[o+1:o+1+n].decode('latin-1'),o+1+n
    e=b.index(0,o); return b[o:e].decode('latin-1'),e+1
def parse(data):
    if struct.unpack_from('<I',data,0)[0] not in (4,): return {}
    o=4; ti=0x1000; T={}
    while o+4<=len(data):
        ln,leaf=struct.unpack_from('<HH',data,o); T[ti]=(leaf,data[o+4:o+2+ln]); o+=2+ln; ti+=1
    return T
def fields(b):
    o=0; out=[]
    while o<len(b):
        if b[o]>=0xf0: o+=b[o]&0xf; continue
        leaf=struct.unpack_from('<H',b,o)[0]; o+=2
        st = leaf<0x1500
        if leaf==0x1400:
            a,i=struct.unpack_from('<HI',b,o); o+=6; off,o=num(b,o); out.append(('base',i,off,''))
        elif leaf in (0x1401,0x1402):
            a,i,vb=struct.unpack_from('<HII',b,o); o+=10; x,o=num(b,o); y,o=num(b,o); out.append(('vbase',i,y,''))
        elif leaf==0x1409:
            p,i=struct.unpack_from('<HI',b,o); o+=6; out.append(('vfptr',i,0,''))
        elif leaf in (0x1405,0x150d):
            a,i=struct.unpack_from('<HI',b,o); o+=6; off,o=num(b,o); n,o=name(b,o,st); out.append(('member',i,off,n+' ['+('-','private','protected','public')[a&3]+']'))
        elif leaf in (0x1406,0x150e):
            a,i=struct.unpack_from('<HI',b,o); o+=6; n,o=name(b,o,st); out.append(('static',i,0,n))
        elif leaf in (0x1407,0x150f):
            c,i=struct.unpack_from('<HI',b,o); o+=6; n,o=name(b,o,st); out.append(('methods',i,c,n))
        elif leaf in (0x140b,0x1511):
            a,i=struct.unpack_from('<HI',b,o); o+=6
            if ((a>>2)&7) in (4,6): o+=4
            n,o=name(b,o,st); out.append(('method',i,(a>>2)&7,n))
        elif leaf in (0x1408,0x1510,0x140d,0x1512):
            p,i=struct.unpack_from('<HI',b,o); o+=6; n,o=name(b,o,st); out.append(('nest',i,0,n))
        elif leaf in (0x0403,0x1502):
            a=struct.unpack_from('<H',b,o)[0]; o+=2; v,o=num(b,o); n,o=name(b,o,st); out.append(('enum',0,v,n))
        elif leaf in (0x140a,0x1404):
            p,i=struct.unpack_from('<HI',b,o); o+=6; out.append(('friend/index',i,0,''))
        else:
            out.append(('?leaf%x'%leaf,0,0,'')); break
    return out
def tname(T,i):
    if i<0x1000: return 'prim%x'%i
    leaf,b=T.get(i,(0,b''))
    if leaf in (0x1004,0x1005,0x1504,0x1505,0x1006,0x1506,0x1007,0x1507):
        try: return cls(T,leaf,b)[0]
        except Exception: return '?'
    if leaf in (0x1002,): return tname(T,struct.unpack_from('<I',b,0)[0])+'*'
    if leaf==0x1001: return 'mod '+tname(T,struct.unpack_from('<I',b,0)[0])
    if leaf==0x1503 or leaf==0x1003: return tname(T,struct.unpack_from('<I',b,0)[0])+'[]'
    return 'leaf%x'%leaf
def cls(T,leaf,b):
    st= leaf<0x1500
    if leaf in (0x1006,0x1506):
        c,p,f=struct.unpack_from('<HHI',b,0); sz,o=num(b,8); n,o=name(b,o,st); return n,sz,f,p
    if leaf in (0x1007,0x1507):
        c,p,u,f=struct.unpack_from('<HHII',b,0); n,o=name(b,12,st); return n,0,f,p
    c,p,f,d,v=struct.unpack_from('<HHIII',b,0); sz,o=num(b,16); n,o=name(b,o,st); return n,sz,f,p
want=set(sys.argv[2:]); seen=set()
for m,obj in Archive(sys.argv[1]).objects():
    for sec in obj.sections:
        if not sec['name'].startswith('.debug$T'): continue
        T=parse(obj.section_bytes(sec))
        for i,(leaf,b) in T.items():
            if leaf not in (0x1004,0x1005,0x1504,0x1505): continue
            try: n,sz,f,p=cls(T,leaf,b)
            except Exception: continue
            if n not in want or p&0x80: continue  # skip forward refs
            fl=fields(T[f][1]) if f in T else []
            key=(n,sz,tuple((k,off,nm) for k,_,off,nm in fl if k in('base','vfptr','member')))
            if key in seen: continue
            seen.add(key)
            print(f'== {n} size {sz} ({m.name})')
            for k,ti,off,nm in fl:
                if k in ('base','vbase'): print(f'   base {tname(T,ti)} @+{off:#x}')
                elif k=='vfptr': print('   vfptr')
                elif k=='member': print(f'   +{off:#x} {nm} : {tname(T,ti)}')
                elif k in ('method','methods'): print(f'   fn {nm}' + (' (virtual)' if k=='method' and off in (1,4,6) else ''))
                elif k.startswith('?'): print('   '+k)
