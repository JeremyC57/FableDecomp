"""unitemu.py : the streams of the test of 00c057d0 through _tr_init, _tr_align and _tr_flush_block of Fable.exe; prints one number per stream for the test"""
import struct,os,zlib; from unicorn import *; from unicorn.x86_const import *
EXE=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',EXE,60)[0]; n=struct.unpack_from('<H',EXE,e+6)[0]; o=struct.unpack_from('<H',EXE,e+20)[0]
U=Uc(UC_ARCH_X86,UC_MODE_32); U.mem_map(0x400000,(struct.unpack_from('<I',EXE,e+24+56)[0]+0xfff)&~0xfff)
for i in range(n):
    vs,va,rs,ro=struct.unpack_from('<IIII',EXE,e+24+o+40*i+8); U.mem_write(0x400000+va,EXE[ro:ro+min(rs,vs or rs)])
H=0x20000000; U.mem_map(H,0x1000000); U.mem_map(0x30000000,0x200000); SP=0x301f0000; STOP=0x40000000; U.mem_map(STOP,0x1000); ST=H+0x100; LB=H+0x10000; DB=H+0x20000; OUT=H+0x100000; DAT=H+0x400000
def call(f,*a):
    sp=SP-4*len(a); U.mem_write(sp,struct.pack('<%dI'%len(a),*a)); U.mem_write(sp-4,struct.pack('<I',STOP)); U.reg_write(UC_X86_REG_ESP,sp-4); U.reg_write(UC_X86_REG_EFLAGS,2); U.emu_start(f,STOP)
def w(o,v): U.mem_write(ST+o,struct.pack('<I',v))
def r32(o): return struct.unpack('<I',U.mem_read(ST+o,4))[0]
g=[0]
def rnd(): g[0]=(g[0]*1103515245+12345)&0xffffffff; return g[0]>>16&0x7fff
LBASE=[3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258]; DBASE=[1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577]
def code(t,v): return max(i for i in range(len(t)) if t[i]<=v)
def block(d,mode,n):
    S=[]
    if mode==3:
        a,b=1,2
        for k in range(18): S+=[(0,33+k)]*a; a,b=b,a+b
        d+=bytes(x[1] for x in S); return S
    if mode==4: return S
    for i in range(n):
        q=rnd()
        if mode==0: c=97+q%5
        elif mode==1: c=q>>3&255
        else:
            if q%3 and len(d)>300:
                l=3+(rnd()%256 if q%8==0 else rnd()%9); far=min(len(d),32768); ds=1+rnd()%(far if q%2 else min(far,40)); ds=far if n<13 and q%2 else ds; S.append((ds,l-3))
                for _ in range(l): d.append(d[-ds])
                continue
            c=32+(q>>4)%(90 if q%5 else 200)
        d.append(c); S.append((0,c))
    return S
def stream(k):
    g[0]=k*7919+1; d=bytearray(); U.mem_write(ST,b'\x33'*0x16b8); w(8,OUT); w(0x14,0); U.mem_write(ST+0x1c,b'\x02'); w(0x7c,0 if k%7==3 else 6); w(0x1690,LB); w(0x169c,DB); call(0xc051c0,ST); nb=1+rnd()%4; nb=4 if k>=88 else nb
    for b in range(nb):
        mode=rnd()%5; cnt=1+rnd()%3000; cnt=1+cnt%12 if rnd()%3==0 or k>=88 else cnt; mode=(2 if b==3 else 3) if k>=88 else mode; al=rnd()%3; nob=rnd()%4==0; at=len(d); S=block(d,mode,cnt); assert len(S)<0x5000
        fr={}
        for ds,lc in S:
            x=257+code(LBASE,lc+3) if ds else lc; fr[x]=fr.get(x,0)+1
            if ds: y=573+code(DBASE,ds); fr[y]=fr.get(y,0)+1
        for x in fr: p=ST+0x8c+4*x; U.mem_write(p,struct.pack('<H',(struct.unpack('<H',U.mem_read(p,2))[0]+fr[x])&0xffff))
        U.mem_write(LB,bytes(x[1] for x in S)+b'\0'); U.mem_write(DB,b''.join(struct.pack('<H',x[0]) for x in S)+b'\0'); w(0x1698,len(S)); U.mem_write(DAT,bytes(d)+b'\0'); p0=r32(0x14); z=len(d)-at; 
        if al==0: call(0xc055d0,ST)
        if not nob: assert z<65536 
        call(0xc057d0,ST,0 if nob else DAT+at,z,1 if b==nb-1 else 0)
    b=bytes(U.mem_read(OUT,r32(0x14))); q=zlib.decompressobj(-15).decompress(b); assert q==bytes(d),(k,len(q),len(d)); assert r32(0x16b4)==0
    t=b+bytes(U.mem_read(ST+0x1c,1))+struct.pack('<I',r32(0x16ac)); v=2166136261
    for c in t: v=((v^c)*16777619)&0xffffffff
    return v,len(b),len(d)
R=[stream(k) for k in range(96)]; print(','.join('0x%08x'%x[0] for x in R)); print('bytes packed',sum(x[1] for x in R),'of',sum(x[2] for x in R))
