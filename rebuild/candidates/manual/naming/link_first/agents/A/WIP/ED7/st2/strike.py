"""strike.py OBJ [N] : 00856780 IsValidStrikeEventName of Fable.exe beside the copy in OBJ: global names and text are random strings (null, empty, equal, shared, other); result and the three flags compared"""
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
o=Ob(OB); fn=[f for f in o.fn if f.startswith('?IsValidStrikeEventName')][0]; place={}; p=OBJ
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

NM={y[0] for q,y,t in o.code(fn)[1] if t==6 and T.get(ah(y[0]))}; NC={int(min(T[ah(x)]),16) for x in NM if 'NullChar' in x}; G=sorted({int(min(T[ah(x)]),16) for x in NM}-NC); print('globals',[hex(g) for g in G],'NullChar',[hex(x) for x in NC])
for g in list(G)+list(NC):
    try: u.mem_map(g&~0xfff,0x1000)
    except U.UcError: pass
W_=[b'',b'a',b'ab',b'hit',b'hit2',b'hi',b'zzz',b'HIT']
hit=set(); E0=0x856780; u.hook_add(U.UC_HOOK_CODE,lambda uc,a,s,x: hit.add(a),None,E0,E0+0x260); h2=set(); u.hook_add(U.UC_HOOK_CODE,lambda uc,a,s,x: h2.add(a),None,place[fn],place[fn]+len(code[fn][0]))
def text(i,w): a=DAT+0x1000+i*0x40; u.mem_write(a,struct.pack('<III',a+16,len(w),9)+b'\0'*4+w+b'\0'); return a
def run(e):
    sp=STK+0x8000; u.mem_write(DAT+0x300,b'\x77'*32); u.mem_write(sp,struct.pack('<IIII',DAT+0xF000,DAT+0x308,DAT+0x30c,DAT+0x310)); u.reg_write(X.UC_X86_REG_ESP,sp); u.reg_write(X.UC_X86_REG_ECX,DAT+0x200); u.reg_write(X.UC_X86_REG_EDX,DAT+0x304)
    u.emu_start(e,DAT+0xF000,count=20000); return u.reg_read(X.UC_X86_REG_ESP)-sp,u.reg_read(X.UC_X86_REG_EAX)&255,bytes(u.mem_read(DAT+0x300,32))
def cmpn(uc,a,s,x):
    sp=uc.reg_read(X.UC_X86_REG_ESP); q,r,n=struct.unpack('<III',bytes(uc.mem_read(sp+4,12))); g=lambda z: bytes(uc.mem_read(z,64)).split(b'\0',1)[0][:n]
    y,z=g(q),g(r); uc.reg_write(X.UC_X86_REG_EAX,(y>z)-(y<z)&0xffffffff); CALLS.add(n)
CALLS=set(); u.mem_write(0xBFEAF8,b'\x90\xc3'); u.hook_add(U.UC_HOOK_CODE,cmpn,None,0xBFEAF8,0xBFEAF8)
def um(uc,acc,a,s,v,x): print('unmapped access',hex(a),'at',hex(uc.reg_read(X.UC_X86_REG_EIP))); return False
u.hook_add(U.UC_HOOK_MEM_UNMAPPED,um)
random.seed(3); c={}; bad=0
for n in range(N):
    P=[]
    for i,g in enumerate(G): v=random.choice([0,1,1,1,2]); a=0 if v==0 else text(i,random.choice(W_)) if v==1 or not P else random.choice(P); P.append(a); u.mem_write(g,struct.pack('<I',a))
    v=random.random(); u.mem_write(DAT+0x200,struct.pack('<I',0 if v<.1 else random.choice(P) if v<.3 else text(20,random.choice(W_)))); x,y=run(E0),run(place[fn]); bad+=x!=y; k=(x[0],x[1],x[2][:20:4].hex()); c[k]=c.get(k,0)+1
print(N,'cases, different',bad,'; outcomes (stack, result, flags)',c)
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
M_=Cs(CS_ARCH_X86,CS_MODE_32); ins=lambda a,b: {i.address for i in M_.disasm(b,a)}
A1=ins(E0,rd(E0,553)); A2=ins(place[fn],bytes(u.mem_read(place[fn],len(code[fn][0])))); print('instructions reached: Fable.exe %d of %d, copy %d of %d'%(len(hit&A1),len(A1),len(h2&A2),len(A2)))
print('lengths given to the CRT compare',sorted(CALLS)[:10])
