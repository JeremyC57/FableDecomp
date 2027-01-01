"""heur.py OBJ [N] : 00978790 of Fable.exe beside the copy of the comparator in OBJ, on the same random inputs, x87 at 53 and at 24 bits. GetPos and _CIpow are supplied, everything else is the real code."""
import os,sys,struct,math,random
OB=sys.argv[1]; N=int(sys.argv[2]) if len(sys.argv)>2 else 20000; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used')
from scan import Ob,T,ah,rd
import unicorn as U; from unicorn import x86_const as X
def f80(b): m,e=struct.unpack('<QH',b); s=-1.0 if e&0x8000 else 1.0; e&=0x7fff; return s*(float('inf') if m==1<<63 else float('nan')) if e==0x7fff else s*math.ldexp(m,e-16383-63)
def t80(x):
    if x!=x: return struct.pack('<QH',3<<62,0x7fff)
    s=0x8000 if math.copysign(1,x)<0 else 0; x=abs(x)
    if x==float('inf'): return struct.pack('<QH',1<<63,0x7fff|s)
    if x==0: return struct.pack('<QH',0,s)
    m,e=math.frexp(x); return struct.pack('<QH',int(math.ldexp(m,64)),e-1+16383|s)
u=U.Uc(U.UC_ARCH_X86,U.UC_MODE_32); u.mem_map(0x400000,0x1000000)
for a in range(0x401000,0x1000000,0x1000): u.mem_write(a,rd(a,0x1000))
DAT=0x5000000; u.mem_map(DAT,0x10000); STK=0x6000000; u.mem_map(STK,0x10000); OBJ=0x7000000; u.mem_map(OBJ,0x20000)
one=rd(0x0122DED8,4); assert struct.unpack('<f',one)[0]==1.0; u.mem_map(0x1400000,0x100000) if False else None
try: u.mem_write(0x0122D000,rd(0x0122D000,0x2000))
except U.UcError: u.mem_map(0x01200000,0x100000) ; u.mem_write(0x0122D000,rd(0x0122D000,0x2000))
# GetPos: mov eax,ecx ; ret    _CIpow: fstp tbyte [A] ; fstp tbyte [B] ; nop (hook) ; fld tbyte [C] ; ret
u.mem_write(0x4C73D0,b'\x89\xc8\xc3'); A,B,C=DAT+0x8000,DAT+0x8010,DAT+0x8020
stub=b'\xdb\x3d'+struct.pack('<I',A)+b'\xdb\x3d'+struct.pack('<I',B)+b'\x90'+b'\xdb\x2d'+struct.pack('<I',C)+b'\xc3'; u.mem_write(0xBFEB40,stub)
ftol=b'\xd9\x3d'+struct.pack('<I',DAT+0x8040)+b'\xd9\x2d'+struct.pack('<I',DAT+0x8044)+b'\xdb\x1d'+struct.pack('<I',DAT+0x8050)+b'\xd9\x2d'+struct.pack('<I',DAT+0x8040)+b'\xa1'+struct.pack('<I',DAT+0x8050)+b'\xc3'; u.mem_write(0xBFEA70,ftol); u.mem_write(DAT+0x8044,struct.pack('<H',0xF7F))
def hp(uc,a,s,d):
    y=f80(bytes(uc.mem_read(A,10))); x=f80(bytes(uc.mem_read(B,10)))
    try: r=math.pow(x,y)
    except OverflowError: r=float('inf') if x>0 else -float('inf')
    except ValueError: r=float('nan')
    uc.mem_write(C,t80(r))
u.hook_add(U.UC_HOOK_CODE,hp,None,0xBFEB40+12,0xBFEB40+12)
o=Ob(OB); fn=[f for f in o.fn if f.startswith('??RCThingCompare_InDirectionOfAndNearestToHeuristicBitch')][0]; place={}; p=OBJ
todo=[fn]; code={}
while todo:
    f=todo.pop()
    if f in place: continue
    d,R,sc,v=o.code(f); place[f]=p; code[f]=(d,R); p+=(len(d)+31)&~15
    for q,y,t in R:
        if t==20 and not T.get(ah(y[0])) or t==20 and ah(y[0]) in o.fn and y[2]>0: todo.append(ah(y[0]))
for f,(d,R) in code.items():
    d=bytearray(d)
    for q,y,t in R:
        k=ah(y[0]); ad=struct.unpack_from('<I',d,q)[0]
        if k in place: to=place[k]
        elif T.get(k): to=int(min(T[k]),16)
        else:
            s=o.sec[y[2]][1]; to=p; u.mem_write(p,s+b'\0'*4); to+=y[1]; p+=(len(s)+31)&~15
        struct.pack_into('<I',d,q,(to+ad-(place[f]+q+4) if t==20 else to+ad)&0xffffffff)
    u.mem_write(place[f],bytes(d))
def run(e,cw):
    sp=STK+0x8000; u.mem_write(sp,struct.pack('<III',DAT+0xF000,DAT+0x200,DAT+0x300)); u.reg_write(X.UC_X86_REG_ESP,sp); u.reg_write(X.UC_X86_REG_ECX,DAT+0x100); u.reg_write(X.UC_X86_REG_FPCW,cw); u.reg_write(X.UC_X86_REG_FPSW,0); u.reg_write(X.UC_X86_REG_FPTAG,0xffff)
    u.emu_start(e,DAT+0xF000,count=5000); assert u.reg_read(X.UC_X86_REG_ESP)==sp+12; return u.reg_read(X.UC_X86_REG_EAX)&255
random.seed(7); F=lambda *v: struct.pack('<%df'%len(v),*v)
def case(kind):
    a=random.uniform(0,6.28); px,py=random.uniform(0,800),random.uniform(0,800); D=(math.cos(a),math.sin(a)); r=lambda: (px+random.uniform(-40,40),py+random.uniform(-40,40))
    q=r(); w=r()
    if kind=='equal': w=q
    if kind=='mirror':   # mirrored about the direction line: the same score by mathematics
        x,y=q[0]-px,q[1]-py; k=2*(x*D[0]+y*D[1]); w=(px+k*D[0]-x,py+k*D[1]-y)
    return F(px,py,*D),F(*q,0),F(*w,0)
for cw in(0x27f,0x07f):
    for kind in('random','mirror','equal'):
        c={}
        for n in range(N):
            this,q,w=case(kind); u.mem_write(DAT+0x100,this); u.mem_write(DAT+0x200,q); u.mem_write(DAT+0x300,w); z=(run(0x978790,cw),run(place[fn],cw)); c[z]=c.get(z,0)+1
        print('cw %x %-7s %d cases, (Fable.exe, copy): %s, different %d'%(cw,kind,N,c,sum(v for k,v in c.items() if k[0]!=k[1])),flush=True)
