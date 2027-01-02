"""rtdd.py FABLE.EXE OBJECT : the 30-byte copy of ??_GCRenderTarget in the object of 0x00A10DC0, with the ~CRenderTarget of the same object, against the
60 bytes of 0x009FBD00. CSurface::Uninitialise 0x009F2E20 and ~CBaseClass 0x0099A2E0 run as in Fable.exe; Release of the surface and operator delete only record."""
import sys,struct,random,hashlib,capstone
from unicorn import *; from unicorn.x86_const import *
exe,obj=sys.argv[1:3]; HOME,UN,BASE,DEL,SURF=0x9fbd00,0x9f2e20,0x99a2e0,0xbfe9bc,0x122f84c
b=open(exe,'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; op=struct.unpack_from('<H',b,pe+20)[0]; S=[struct.unpack_from('<8sIIII',b,pe+24+op+40*i) for i in range(n)]
def rd(a,k):
    s=next(s for s in S if 0x400000+s[2]<=a<0x400000+s[2]+max(s[1],s[3])); return b[s[4]+a-0x400000-s[2]:][:k]
def body(name):
    o=open(obj,'rb').read(); sp,ns=struct.unpack_from('<II',o,8); st=sp+18*ns; i=0; N={}; D={}
    while i<ns:
        e=o[sp+18*i:sp+18*i+18]; z,q=struct.unpack_from('<II',e); N[i]=(o[st+q:o.index(b'\0',st+q)] if z==0 else e[:8].rstrip(b'\0')).decode(); v,sec,ty,sc,aux=struct.unpack_from('<IhHBB',e,8)
        if sec>0 and N[i]==name: D=(v,sec)
        i+=1+aux
    v,sec=D; s=struct.unpack_from('<8sIIIIIIHHI',o,20+40*(sec-1)); return o[s[4]+v:s[4]+s[3]],[(struct.unpack_from('<IIH',o,s[5]+10*k)) for k in range(s[7])],N
G,GR,N=body('??_GCRenderTarget@@UAEPAXI@Z'); K,KR,_=body('??1CRenderTarget@@UAE@XZ'); COPY,DT=0x20000,0x20100
AT={'??1CRenderTarget@@UAE@XZ':DT,'??3@YAXPAX@Z':DEL,'??_7CSurface@@6B@':SURF,'?Uninitialise@CSurface@@QAEXXZ':UN,'??1CBaseClass@@UAE@XZ':BASE}
def placed(c,R,at):
    c=bytearray(c)
    for p,i,t in R: x=struct.unpack_from('<I',c,p)[0]+AT[N[i]]; struct.pack_into('<I',c,p,(x-(at+p+4) if t==20 else x)&0xffffffff)
    return bytes(c)
g,k=placed(G,GR,COPY),placed(K,KR,DT); home=rd(HOME,60); D,T,R=0x200000,0x300000,0x400000-0x1000
def run(at,mem,flags,regs,parts=(),seen=None):
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x20000,0x1000); u.mem_map(D,0x2000); u.mem_map(T,0x2000); u.mem_map(R,0x1000); u.mem_map(0x99a000,0x1000); u.mem_map(0x9f2000,0x1000); u.mem_map(0x9fb000,0x1000); u.mem_map(0xbfe000,0x1000)
    for a,c in ((HOME,home),(UN,rd(UN,32)),(BASE,rd(BASE,7)),(DEL,b'\xc3'),(R,b'\xc2\x04\0'),*parts): u.mem_write(a,c)
    u.mem_write(D,mem); sp=T+0x1000; u.mem_write(sp,struct.pack('<III',R+0xf00,flags,0x5a5a5a5a))
    for r,v in zip((UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP,UC_X86_REG_EDX,UC_X86_REG_EAX),regs): u.reg_write(r,v)
    u.reg_write(UC_X86_REG_ECX,D); u.reg_write(UC_X86_REG_ESP,sp); E=[]
    def code(q,a,z,x):
        if seen is not None: seen.add(a)
        if a in(UN,BASE): E.append((hex(a),q.reg_read(UC_X86_REG_ECX)))
        if a in(R,DEL): E.append(('Release' if a==R else 'delete',struct.unpack('<I',q.mem_read(q.reg_read(UC_X86_REG_ESP)+4,4))[0]))
    u.hook_add(UC_HOOK_CODE,code); u.hook_add(UC_HOOK_MEM_WRITE,lambda q,t,a,z,v,x:None if T<=a<T+0x2000 else E.append(('write',a,z,v&0xffffffff)))
    try: u.emu_start(at,R+0xf00,count=3000)
    except UcError as e: return 'fault'
    if u.reg_read(UC_X86_REG_EIP)!=R+0xf00: return 'endless'
    return [u.reg_read(r) for r in (UC_X86_REG_EAX,UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP,UC_X86_REG_ESP)],bytes(u.mem_read(D,0x2000)),E
rnd=random.Random(11); cases=[]
for q in range(320):
    m=bytearray(rnd.randbytes(0x2000)); f=rnd.getrandbits(32)&~1|(q&1)
    if q<8: f=q&1
    for side,off in((1,4),(2,0x14)):
        t=D+0x100*side if q&(2*side) else 0; struct.pack_into('<I',m,off+4,t)
        if t: struct.pack_into('<I',m,t-D,D+0x400*side); struct.pack_into('<I',m,0x400*side+8,R)
    cases.append((bytes(m),f,[rnd.getrandbits(32) for _ in range(6)]))
P=((COPY,g),(DT,k)); sh,sc=set(),set(); bad=0; kinds=set()
for m,f,r in cases: a=run(HOME,m,f,r,(),sh); c=run(COPY,m,f,r,P,sc); bad+=a!=c or isinstance(a,str); kinds.add((f&1,sum(x[0]=='Release' for x in a[2]),len(a[2])))
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); L=lambda c,at:list(md.disasm(c,at)); cov=lambda c,at,s:'%d of %d'%(sum(i.address in s for i in L(c,at)),len(L(c,at)))
mask=lambda c,R:hashlib.sha1(c).hexdigest()
print('home 0x%08X %d bytes sha1 %s'%(HOME,len(home),hashlib.sha1(home).hexdigest())); print('copy ??_GCRenderTarget@@UAEPAXI@Z %d bytes sha1 %s ; ??1CRenderTarget@@UAE@XZ %d bytes sha1 %s (bytes as they stand in the object)'%(len(G),mask(G,GR),len(K),mask(K,KR)))
print('runs',len(cases),'different',bad,'; bit 0, calls of Release, events:',sorted(kinds)); print('instructions run: home %s, copy %s, its ~CRenderTarget %s'%(cov(home,HOME,sh),cov(g,COPY,sc),cov(k,DT,sc)))
def blocks(c,at,seen):
    I=L(c,at); cut={at}|{int(i.op_str,16) for i in I if i.mnemonic[0]=='j' and i.op_str.startswith('0x') and at<=int(i.op_str,16)<at+len(c)}|{i.address+i.size for i in I if i.mnemonic[0]=='j'}; cut={x for x in cut if x<at+len(c)}; return '%d/%d'%(len(cut&seen),len(cut))
print('blocks run: home %s, copy %s, its ~CRenderTarget %s'%(blocks(home,HOME,sh),blocks(g,COPY,sc),blocks(k,DT,sc)))
print('the ~CRenderTarget of the object is Fable.exe 0x004979A0:',placed(K,KR,0x4979a0)==rd(0x4979a0,39))
a=run(HOME,*cases[7]); print('events of the run with both surfaces and bit 0:'); [print('  ',' '.join(hex(y) if isinstance(y,int) else y for y in x)) for x in a[2]]
left=[]
for which,(at,c) in enumerate(P):
    f=t=0
    for i in L(c,at):
        for how in('nop','byte'):
            q=bytearray(c); o=i.address-at
            if how=='nop': q[o:o+i.size]=b'\x90'*i.size
            else: q[o+i.size-1]^=4
            pp=list(P); pp[which]=(at,bytes(q)); hit=any(run(COPY,m,x,r,pp)!=run(HOME,m,x,r) for m,x,r in cases[:24]); f+=hit; t+=1; hit or left.append('%x %s %s %s'%(i.address,how,i.mnemonic,i.op_str))
    print('mistakes in','the copy' if which==0 else 'its ~CRenderTarget','found',f,'of',t)
print('not found',left)
