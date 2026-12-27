#!/usr/bin/env python3
"""objcmp.py A.obj B.obj: compare all named COMDAT sections (bytes and relocation targets); prints added, gone, changed."""
import sys,struct
def rd(p):
    d=open(p,'rb').read(); m,n,ts,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',d,0); st=ps+18*ns
    def nm(b): return b.rstrip(b'\0').decode('latin1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack('<I',b[4:])[0]:].split(b'\0',1)[0].decode('latin1')
    S=[struct.unpack_from('<8sIIIIIIHHI',d,20+oh+40*i) for i in range(n)]; Y={}; i=0; own={}
    while i<ns:
        b,v,sc,ty,cl,na=struct.unpack_from('<8sIhHBB',d,ps+18*i); Y[i]=nm(b)
        if sc>0 and cl==2 and v==0: own.setdefault(sc,Y[i])
        elif sc>0 and cl==2: own.setdefault((sc,'x'),Y[i])
        i+=1+na
    R={}
    for k,s in enumerate(S,1):
        name=s[0].rstrip(b'\0').decode('latin1')
        if name.startswith('.debug') or name=='.drectve': continue
        o=own.get(k) or own.get((k,'x')) or name; rel=[]
        for j in range(s[7]):
            va,sy,t=struct.unpack_from('<IIH',d,s[5]+10*j); y=Y.get(sy,'?'); rel.append((va,t,'$L' if y.startswith(('$L','$T','__ehhandler','.')) else y))
        R.setdefault((o,name),[]).append((d[s[4]:s[4]+s[3]] if s[4] else s[3],rel,s[9]&0x1000))
    return R
a,b=rd(sys.argv[1]),rd(sys.argv[2]); same=0
for k in sorted(set(a)|set(b)):
    if k not in b: print('GONE ',k[0][:150],k[1])
    elif k not in a: print('ADDED',k[0][:150],k[1])
    elif a[k]!=b[k]: print('DIFF ',k[0][:150],k[1],len(a[k][0][0]) if isinstance(a[k][0][0],bytes) else '',len(b[k][0][0]) if isinstance(b[k][0][0],bytes) else '')
    else: same+=1
print('same',same,'of',len(set(a)|set(b)))
