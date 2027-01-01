"""emusort.py : both ProcessCoverThingList of Fable.exe (00979260, 0097AAE0) with their whole sort, and objects of the two units, on the same lists (module; run by emurun.py).
Supplied: GetPItem, Normalise, _CIpow (math.pow), _ftol2, memmove, GetPos (also the recorder: every comparison reads two positions). Everything else is the real code."""
import os,sys,struct,math,random
sys.path.insert(0,os.environ['KEEP']+'/used'); AR=sys.argv[1:]; sys.argv=sys.argv[:1]
from scan import Ob,T,ah,rd
import unicorn as U,capstone; from unicorn import x86_const as X
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def f80(b): m,e=struct.unpack('<QH',b); s=-1.0 if e&0x8000 else 1.0; e&=0x7fff; return s*(float('inf') if m==1<<63 else float('nan')) if e==0x7fff else s*math.ldexp(m,e-16383-63)
def t80(x):
    if x!=x: return struct.pack('<QH',3<<62,0x7fff)
    s=0x8000 if math.copysign(1,x)<0 else 0; x=abs(x)
    if x==float('inf'): return struct.pack('<QH',1<<63,0x7fff|s)
    if x==0: return struct.pack('<QH',0,s)
    m,e=math.frexp(x); return struct.pack('<QH',int(math.ldexp(m,64)),e-1+16383|s)
u=U.Uc(U.UC_ARCH_X86,U.UC_MODE_32); u.mem_map(0x400000,0x1000000)
for a in range(0x401000,0x1000000,0x1000): u.mem_write(a,rd(a,0x1000))
DAT=0x5000000; u.mem_map(DAT,0x40000); STK=0x6000000; u.mem_map(STK,0x20000); OBJ=0x7000000; u.mem_map(OBJ,0x40000)
try: u.mem_write(0x0122D000,rd(0x0122D000,0x2000))
except U.UcError: u.mem_map(0x01200000,0x100000); u.mem_write(0x0122D000,rd(0x0122D000,0x2000))
# thing: position at +0x40 of its 0x80 bytes. GetPos = lea eax,[ecx+40h] ; ret   GetPItem = mov eax,[ecx+4] ; ret
u.mem_write(0x4C73D0,b'\x8d\x41\x40\xc3'); u.mem_write(0xA01B50,b'\x8b\x41\x04\xc3'); A,B,C=DAT+0x8000,DAT+0x8010,DAT+0x8020
u.mem_write(0xBFEB40,b'\xdb\x3d'+struct.pack('<I',A)+b'\xdb\x3d'+struct.pack('<I',B)+b'\x90'+b'\xdb\x2d'+struct.pack('<I',C)+b'\xc3')
u.mem_write(0xBFEA70,b'\xd9\x3d'+struct.pack('<I',DAT+0x8040)+b'\xd9\x2d'+struct.pack('<I',DAT+0x8044)+b'\xdf\x3d'+struct.pack('<I',DAT+0x8050)+b'\xd9\x2d'+struct.pack('<I',DAT+0x8040)+b'\xa1'+struct.pack('<I',DAT+0x8050)+b'\xc3'); u.mem_write(DAT+0x8044,struct.pack('<H',0xF7F))
NRM=0xA14540; u.mem_write(DAT+0x8060,struct.pack('<f',0.5))   # Normalise: the lists give the direction at twice its length, so halving is exact
u.mem_write(NRM,b'\xd9\x01\xd8\x0d'+struct.pack('<I',DAT+0x8060)+b'\xd9\x19\xd9\x41\x04\xd8\x0d'+struct.pack('<I',DAT+0x8060)+b'\xd9\x59\x04\x8b\xc1\xc3')
MM=0xBFEAE6; u.mem_write(MM,b'\x90\xc3')
def hp(uc,a,s,d):
    y=f80(bytes(uc.mem_read(A,10))); x=f80(bytes(uc.mem_read(B,10)))
    try: r=math.pow(x,y)
    except OverflowError: r=float('inf')
    except ValueError: r=float('nan')
    uc.mem_write(C,t80(r))
u.hook_add(U.UC_HOOK_CODE,hp,None,0xBFEB40+12,0xBFEB40+12)
def hm(uc,a,s,d):
    sp=uc.reg_read(X.UC_X86_REG_ESP); t,f,n=struct.unpack('<3I',uc.mem_read(sp+4,12)); uc.mem_write(t,bytes(uc.mem_read(f,n))); uc.reg_write(X.UC_X86_REG_EAX,t)
u.hook_add(U.UC_HOOK_CODE,hm,None,MM,MM)
THG=DAT+0x10000; LOG=[]
u.hook_add(U.UC_HOOK_CODE,lambda uc,a,s,d: LOG.append((uc.reg_read(X.UC_X86_REG_ECX)-THG)//0x80),None,0x4C73D0,0x4C73D0)
SEEN=set(); u.hook_add(U.UC_HOOK_CODE,lambda uc,a,s,d: SEEN.add(a),None,0x978000,0x97BFFF); u.hook_add(U.UC_HOOK_CODE,lambda uc,a,s,d: SEEN.add(a),None,OBJ,OBJ+0x3ffff)
base=OBJ
def load(OB,want):
    global base
    o=Ob(OB); fn=[f for f in o.fn if want in f][0]; place={}; p=base; todo=[fn]; code={}
    while todo:
        f=todo.pop()
        if f in place: continue
        d,R,sc,v=o.code(f); place[f]=p; code[f]=(d,R); p+=(len(d)+31)&~15
        for q,y,t in R:
            k=ah(y[0])
            if t==20 and k in o.fn: todo.append(k)
    for f,(d,R) in code.items():
        d=bytearray(d)
        for q,y,t in R:
            k=ah(y[0]); ad=struct.unpack_from('<I',d,q)[0]
            if k in place: to=place[k]
            elif 'GetPos@CThing' in k: to=0x4C73D0
            elif 'GetPItem' in k: to=0xA01B50
            elif 'Normalise@C2DVector' in k: to=NRM
            elif k=='__CIpow': to=0xBFEB40
            elif k=='__ftol2': to=0xBFEA70
            elif k=='_memmove': to=MM
            else:
                assert y[2]>0,(f,k); s=o.sec[y[2]][1]; to=p; u.mem_write(p,bytes(s)+b'\0'*4); to+=y[1]; p+=(len(s)+31)&~15
            struct.pack_into('<I',d,q,(to+ad-(place[f]+q+4) if t==20 else to+ad)&0xffffffff)
        u.mem_write(place[f],bytes(d))
    base=(p+0xfff)&~0xfff; return place[fn],{f:(place[f],len(code[f][0])) for f in place}
OFF=[0x4,0x18]   # where the creature is found: this+OFF[0] -> brain, brain+OFF[1] -> creature (from the code of 00979260)
def run(e,origin,target,pts,cw=0x27f):
    """things 0 = creature, 1 = target, 2.. = the list; returns (order, comparisons) or None when the code left the list"""
    F=lambda *v: struct.pack('<3f',*v,0.0)
    u.mem_write(THG,b'\0'*0x80*(len(pts)+3))
    for i,q in enumerate([origin,target]+list(pts)): u.mem_write(THG+0x80*i+0x40,F(*q))
    th=DAT+0x100; br=DAT+0x200; LST=DAT+0x1000; n=len(pts)
    u.mem_write(th,b'\0'*0x100); u.mem_write(th+OFF[0],struct.pack('<I',br)); u.mem_write(br,b'\0'*0x100); u.mem_write(br+OFF[1],struct.pack('<I',THG)); u.mem_write(th+0x18,struct.pack('<I',THG+0x80))
    vec=DAT+0x400; u.mem_write(vec,struct.pack('<3I',LST,LST+4*n,LST+4*n)); u.mem_write(LST-64,struct.pack('<16I',*[0]*16)); u.mem_write(LST,struct.pack('<%dI'%(n+16),*[THG+0x80*(i+2) for i in range(n)],*[0]*16))
    sp=STK+0x18000; u.mem_write(sp,struct.pack('<II',DAT+0xF000,vec))
    for r,v in((X.UC_X86_REG_ESP,sp),(X.UC_X86_REG_ECX,th),(X.UC_X86_REG_FPCW,cw),(X.UC_X86_REG_FPSW,0),(X.UC_X86_REG_FPTAG,0xffff)): u.reg_write(r,v)
    LOG.clear()
    try: u.emu_start(e,DAT+0xF000,count=20000000)
    except U.UcError: return None
    if u.reg_read(X.UC_X86_REG_ESP)!=sp+8: return None
    L=[x-2 for x in LOG]
    if any(x<-2 or x>=n for x in L): return None
    return [(x-THG)//0x80-2 for x in struct.unpack('<%dI'%n,bytes(u.mem_read(LST,4*n)))],L[3:]
def partial(e,origin,d,pts,mid,cw=0x27f):
    """__partial_sort(first, first + mid, last, 0, {origin, d}) called directly: the sort itself always passes middle = last"""
    u.mem_write(THG,b'\0'*0x80*(len(pts)+3))
    for i,q in enumerate([origin,origin]+list(pts)): u.mem_write(THG+0x80*i+0x40,struct.pack('<3f',*q,0.0))
    LST=DAT+0x1000; n=len(pts); u.mem_write(LST,struct.pack('<%dI'%n,*[THG+0x80*(i+2) for i in range(n)])); sp=STK+0x18000
    u.mem_write(sp,struct.pack('<3I4f',DAT+0xF000,LST+4*n,0,*origin,*d))
    for r,v in((X.UC_X86_REG_ESP,sp),(X.UC_X86_REG_ECX,LST),(X.UC_X86_REG_EDX,LST+4*mid),(X.UC_X86_REG_FPCW,cw),(X.UC_X86_REG_FPSW,0),(X.UC_X86_REG_FPTAG,0xffff)): u.reg_write(r,v)
    LOG.clear(); u.emu_start(e,DAT+0xF000,count=20000000); assert u.reg_read(X.UC_X86_REG_ESP)==sp+4+24
    return [(x-THG)//0x80-2 for x in struct.unpack('<%dI'%n,bytes(u.mem_read(LST,4*n)))],[x-2 for x in LOG]
