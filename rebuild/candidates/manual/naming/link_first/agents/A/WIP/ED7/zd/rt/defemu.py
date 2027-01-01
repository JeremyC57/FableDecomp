"""defemu.py : the streams of the test of 00c006a0 through deflateInit_, deflateInit2_, deflate, deflateReset and deflateEnd of Fable.exe in the emulator. _tr_init, _tr_flush_block,
_tr_align, _tr_stored_block, zcalloc and zcfree are the same small stand-ins as in the test. Prints one number per stream"""
import struct,os,sys; from unicorn import *; from unicorn.x86_const import *
EXE=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',EXE,60)[0]; n=struct.unpack_from('<H',EXE,e+6)[0]; o=struct.unpack_from('<H',EXE,e+20)[0]
U=Uc(UC_ARCH_X86,UC_MODE_32); U.mem_map(0x400000,(struct.unpack_from('<I',EXE,e+24+56)[0]+0xfff)&~0xfff)
for i in range(n):
    vs,va,rs,ro=struct.unpack_from('<IIII',EXE,e+24+o+40*i+8); U.mem_write(0x400000+va,EXE[ro:ro+min(rs,vs or rs)])
H=0x20000000; U.mem_map(H,0x1000000); U.mem_map(0x30000000,0x200000); SP=0x301f0000; STOP=0x40000000; U.mem_map(STOP,0x1000); ZS=H+0x100; VER=H+0x200; IN=H+0x1000; OUT=H+0x100000; POOL=H+0x200000
ZA,ZF=STOP+0x100,STOP+0x200; U.mem_write(ZA,b'\xc3'); U.mem_write(ZF,b'\xc3'); M=0xffffffff
g=dict(h=0,pool=0,calls=0,fail=0,seed=0); cov=[0]*16
def rnd(): g['seed']=(g['seed']*1103515245+12345)&M; return g['seed']>>16&0x7fff
def note(v): g['h']=((g['h']^(v&M))*16777619)&M
def nb(b):
    h=g['h']
    for c in b: h=((h^c)*16777619)&M
    g['h']=h
def r32(a): return struct.unpack('<I',U.mem_read(a,4))[0]
def w32(a,*v): U.mem_write(a,struct.pack('<%dI'%len(v),*[x&M for x in v]))
def put(s,c): p=r32(s+0x14); U.mem_write(r32(s+8)+p,bytes([c&255])); w32(s+0x14,p+1)
def clear(s): U.mem_write(s+0x8c,bytes(4*286)); U.mem_write(s+0x980,bytes(4*30)); w32(s+0x1698,0)
def hook(uc,a,sz,u):
    sp=U.reg_read(UC_X86_REG_ESP); A=struct.unpack('<5I',U.mem_read(sp,20))[1:]; r=None
    if a in(ZA,0xc06030):
        note(1 if a==ZA else 2); note(A[1]); note(A[2]); g['calls']+=1
        if g['calls']==g['fail']: r=0
        else: r=POOL+g['pool']; g['pool']+=(A[1]*A[2]+31)&~15; assert g['pool']<0x80000
    elif a in(ZF,0xc06050): note(3 if a==ZF else 4); note(A[1]-POOL)
    elif a==0xc051c0: note(5); clear(A[0])
    elif a==0xc055d0: note(6); put(A[0],0xa1)
    elif a==0xc05530: note(7); note(A[1]); note(A[2]); note(A[3]); put(A[0],0xb2)
    elif a==0xc057d0:
        s,buf,ln,eof=A; k=r32(s+0x1698); note(8); note(k); note(ln); note(eof); note(1 if buf else 0)
        if buf: nb(U.mem_read(buf,ln))
        for x in struct.unpack('<%dH'%k,U.mem_read(r32(s+0x169c),2*k)) if k else (): note(x)
        nb(U.mem_read(r32(s+0x1690),k)) if k else 0
        for x in struct.unpack('<572H',U.mem_read(s+0x8c,4*286))[::2]+struct.unpack('<60H',U.mem_read(s+0x980,120))[::2]: note(x)
        for i in range(1+k%5): put(s,g['h']>>(8*(i&3)))
        clear(s); cov[9]+=1
    if r is not None: U.reg_write(UC_X86_REG_EAX,r)
for a in(ZA,ZF,0xc06030,0xc06050,0xc051c0,0xc055d0,0xc05530,0xc057d0): U.mem_write(a,b'\xc3'); U.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
def call(f,*a):
    sp=SP-4*len(a); w32(sp,*a); w32(sp-4,STOP); U.reg_write(UC_X86_REG_ESP,sp-4); U.reg_write(UC_X86_REG_EFLAGS,2); U.emu_start(f,STOP); return U.reg_read(UC_X86_REG_EAX)
def msg():
    p=r32(ZS+0x18); b=b''
    if p:
        while U.mem_read(p,1)!=b'\0': b+=bytes(U.mem_read(p,1)); p+=1
    note(len(b)); nb(b)
def data(size,kind):
    d=bytearray()
    while len(d)<size:
        q=rnd()
        if kind and q%kind==0 and d:
            l=3+(rnd()%300 if q%7==0 else rnd()%12); far=min(len(d),40000); ds=1+rnd()%(far if q%2 else min(far,24)); ds=1 if q%5==0 else ds
            for _ in range(l): d.append(d[-ds])
        elif not kind and q%16==0 and len(d)>4100:
            ds=4096+(q>>5&1)
            for _ in range(3): d.append(d[-ds])
        else: d.append(97+(q>>3)%6 if kind>1 else q>>4&255)
    return bytes(d[:size])
def deflate(flush,out):
    st=r32(ZS+0x1c); a=r32(ZS+0xc); w32(ZS+0x10,out); r=call(0xc006a0,ZS,flush); note(r); msg(); m=r32(ZS+0xc); nb(U.mem_read(a,m-a)) if m>a else 0
    for x in(4,8,0x10,0x14,0x2c,0x30): note(r32(ZS+x))
    for x in(4,0x14,0x18,0x1c,0x20,0x24,0x28,0x2c,0x34,0x40,0x44,0x48,0x4c,0x50,0x54,0x58,0x5c,0x60,0x64,0x68,0x6c,0x70,0x74,0x78,0x7c,0x80,0x84,0x88): note(r32(st+x))
    return r
def stream(k):
    g.update(h=2166136261,pool=0,calls=0,seed=k*7919+1,fail=0); U.mem_write(POOL,b'\xa5'*0x80000); U.mem_write(VER,b'1.2.1\0'); U.mem_write(ZS,bytes(56))
    level=rnd()%10; strat=rnd()%4; wb=9+rnd()%7; mem=1+rnd()%9; wrap=rnd()%3; size=rnd()%(9000 if k%8 else 32768); kind=rnd()%5; out=1+rnd()%40 if rnd()%3==0 else 0x40000; own=rnd()%2; plain=rnd()%8==0
    if k%16==8: size=75000; wb=15
    if k%16==3: size=5000+size%4000; wb=12+k%4; level=0; mem=1+k%3
    if k%16==11: size=9000; wb=15; level=4+k%6; strat=0; kind=0
    if rnd()%4==0: wb=8 if rnd()%2 else wb
    wb=(wb,-wb,wb+16)[wrap]
    if k%12==5: g['fail']=1+rnd()%5
    if k%12==7:                                       # arguments that deflateInit2_ refuses, and the default level
        q=rnd()%10; level,strat,wb,mem=(10 if q==0 else -2 if q==1 else -1 if q==2 else level),(4 if q==3 else -1 if q==4 else strat),(7 if q==5 else 32 if q==6 else wb),(0 if q==7 else 10 if q==8 else mem)
    if own: w32(ZS+0x20,ZA,ZF)
    if k%12==11: u=k//12%4; r=call(0xc01f90,0 if u==1 else ZS,level,7 if u==3 else 8,wb,mem,strat,0 if u==0 else VER,52 if u==2 else 56)
    elif plain: r=call(0xc021c0,ZS,level,VER,56)
    else: r=call(0xc01f90,ZS,level,8,wb,mem,strat,VER,56)
    note(r); msg(); cov[0 if r==0 else 1]+=1
    if r: return g['h']
    d=data(size,kind); U.mem_write(IN,d+b'\0'); rounds=1+(rnd()%4==0)
    for t in range(rounds):
        at=0; w32(ZS+0xc,OUT)
        while at<len(d):
            q=rnd()%2; c=min(len(d)-at,1+rnd()%(len(d) if q else 700)); fl=rnd()%4; w32(ZS,IN+at,c); at+=c
            for i in range(400):
                r=deflate(fl,out)
                if r or not r32(ZS+4) and r32(ZS+0x10): break
            if r>>31 and r&M!=0xfffffffb: return g['h']
            if rnd()%5==0: deflate(fl,out)
        if rnd()%16==0: w32(ZS+4,0); note(call(0xc006a0,ZS,5)); deflate(0,0)
        if rnd()%6: 
            for i in range(20000):
                r=deflate(4,out)
                if r: break
            cov[2]+=r==1; deflate(4,8); deflate(1,8)
        s=r32(ZS+0x1c); nb(U.mem_read(r32(s+0x3c),2*r32(s+0x44))); nb(U.mem_read(r32(s+0x38),2*r32(s+0x24)))
        if t+1<rounds: note(call(0xc01b60,ZS)); cov[3]+=1; msg()
    r=call(0xc00ae0,ZS); note(r); note(r32(ZS+0x1c)); cov[4 if r==0 else 5]+=1; note(call(0xc00ae0,ZS)); note(call(0xc01b60,ZS)); note(call(0xc006a0,ZS,0)); return g['h']
N=96; R=[stream(k) for k in range(N)]; print(','.join('0x%08x'%x for x in R)); print('init ok %d refused %d finished %d reset %d end ok %d end busy %d blocks %d'%(tuple(cov[:6])+(cov[9],)))
