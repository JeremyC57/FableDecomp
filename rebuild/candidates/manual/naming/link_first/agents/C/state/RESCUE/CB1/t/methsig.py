#!/usr/bin/env python3
# methsig.py TPI ^Class$ [method regex]: the methods of a class record with return type and parameter types
import re,struct,sys,os
S=os.environ['S']; sys.argv0=sys.argv[:]
pat=sys.argv[2]; mre=re.compile(sys.argv[3] if len(sys.argv)>3 else '.')
sys.argv=[sys.argv[0],sys.argv[1],'^$']
exec(open(S+'/research/meth_all.py').read().split("rec=load(")[0]); rec=load(sys.argv[1])
P={3:'void',0x10:'char',0x20:'uchar',0x68:'schar',0x70:'char',0x71:'wchar_t',0x11:'short',0x21:'ushort',0x72:'short',0x73:'ushort',0x12:'long',0x22:'ulong',0x74:'int',0x75:'uint',0x40:'float',0x41:'double',0x30:'bool',0x76:'__int64',0x77:'unsigned __int64'}
def T(t,d=0):
    if t<0x1000:
        b=P.get(t&0xff,'t%x'%(t&0xff)); return b+('*' if t&0x700 else '')
    if d>6: return '..'
    k,b=rec[t]
    if k==0x1001: u,m=struct.unpack_from("<IH",b,0); return ('const ' if m&1 else '')+T(u,d+1)
    if k==0x1002: u,a=struct.unpack_from("<II",b,0); return T(u,d+1)+('&' if (a>>5)&7==1 else '*')+('const' if a&0x400 else '')
    if k in(0x1504,0x1505): return cstr(b,numleaf(b,16)[1])[0]
    if k==0x1507: return 'enum '+cstr(b,12)[0]
    if k==0x1506: return cstr(b,numleaf(b,8)[1])[0]
    if k==0x1503: return T(struct.unpack_from("<I",b,0)[0],d+1)+'[]'
    if k in(0x1008,0x1009): return F(t)
    return 'k%x'%k
def F(t):
    k,b=rec[t]
    if k==0x1008: r,c,a,n,al=struct.unpack_from("<IBBHI",b,0); th=0
    else: r,cl,th,c,a,n,al,adj=struct.unpack_from("<IIIBBHIi",b,0)
    kb=rec[al][1]; cnt=struct.unpack_from("<I",kb,0)[0]
    ps=[T(x) for x in struct.unpack_from("<%dI"%cnt,kb,4)]
    c='const' if th and 'const' in T(th).replace(T(th).split(' ')[-1],'') else ''
    return '%s (%s) %s'%(T(r),', '.join(ps),c)
for ti,(k,b) in rec.items():
    if k not in(0x1504,0x1505): continue
    cnt,prop,fl=struct.unpack_from("<HHI",b,0)
    if prop&0x80: continue
    sz,p=numleaf(b,16); nm,p=cstr(b,p)
    if not re.search(pat,nm): continue
    print('%x %s size %d'%(ti,nm,sz))
    fb=rec[fl][1]; o=0
    while o<len(fb):
        lk=struct.unpack_from("<H",fb,o)[0]
        if lk==0x1511:
            at,t=struct.unpack_from("<HI",fb,o+2); q=o+8; v=''
            if ((at>>2)&7) in(4,6): v=' vt+%x'%struct.unpack_from("<I",fb,q)[0]; q+=4
            n,q=cstr(fb,q)
            if mre.search(n): print(' ',n,F(t),'attr=%x'%at+v)
        elif lk==0x150f:
            c,ml=struct.unpack_from("<HI",fb,o+2); n,q=cstr(fb,o+8); mb=rec[ml][1]; z=0
            while z+8<=len(mb):
                at,_,ty=struct.unpack_from("<HHI",mb,z); z+=8; v=''
                if ((at>>2)&7) in(4,6): v=' vt+%x'%struct.unpack_from("<I",mb,z)[0]; z+=4
                if mre.search(n): print(' ',n,F(ty),'attr=%x'%at+v)
        elif lk==0x1400: _,q=numleaf(fb,o+8)
        elif lk==0x1409: q=o+8
        elif lk==0x150d:
            t=struct.unpack_from("<I",fb,o+4)[0]; off,q=numleaf(fb,o+8); n,q=cstr(fb,q); print('  +%x'%off,n,T(t))
        elif lk==0x150e: n,q=cstr(fb,o+8)
        elif lk==0x1510: n,q=cstr(fb,o+8)
        else: print('  leaf %x stop'%lk); break
        o=pad(fb,q)
