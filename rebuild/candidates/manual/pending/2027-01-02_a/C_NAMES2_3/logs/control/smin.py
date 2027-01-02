import sys,struct,random,hashlib
from unicorn import *; from unicorn.x86_const import *
def body(obj,name):
    b=open(obj,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; sp,ns=struct.unpack_from('<II',b,8); st=sp+18*ns; i=0
    while i<ns:
        e=b[sp+18*i:sp+18*i+18]; z,o=struct.unpack_from('<II',e)
        nm=(b[st+o:b.index(b'\0',st+o)] if z==0 else e[:8].rstrip(b'\0')).decode()
        v,sec,ty,sc,aux=struct.unpack_from('<IhHBB',e,8)
        if nm==name and sec>0:
            s=struct.unpack_from('<8sIIIIIIHHI',b,20+40*(sec-1)); return b[s[4]+v:s[4]+s[3]],s[7]
        i+=1+aux
exe,obj=sys.argv[1:3]; N='?_S_minimum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z'
b=open(exe,'rb').read(); pe=struct.unpack_from('<I',b,0x3c)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; op=struct.unpack_from('<H',b,pe+20)[0]
for i in range(ns):
    s=struct.unpack_from('<8sIIII',b,pe+24+op+40*i)
    if 0x400000+s[2]<=0x41c7e0<0x400000+s[2]+s[3]: home=b[s[4]+0x41c7e0-0x400000-s[2]:][:26]
copy,nr=body(obj,N); print('home',home.hex()); print('copy',copy.hex(),'relocations',nr,'sha1',hashlib.sha1(copy).hexdigest())
C,D,T=0x10000,0x200000,0x300000
def run(code,mem,node,regs,seen=None):
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(C,0x1000); u.mem_map(D,0x10000); u.mem_map(T,0x2000); u.mem_write(C,code); u.mem_write(D,mem); sp=T+0x1000; u.mem_write(sp,struct.pack('<III',C+0xf00,node,0x5a5a5a5a))
    for r,v in zip((UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP,UC_X86_REG_ECX,UC_X86_REG_EDX,UC_X86_REG_EAX),regs): u.reg_write(r,v)
    u.reg_write(UC_X86_REG_ESP,sp); w=[]; u.hook_add(UC_HOOK_MEM_WRITE,lambda *a:w.append(a[3]) and None)
    if seen is not None: u.hook_add(UC_HOOK_CODE,lambda q,a,z,x:seen.add(a-C) and None)
    try: u.emu_start(C,C+0xf00,count=20000)
    except UcError as e: return 'fault %s'%e
    if u.reg_read(UC_X86_REG_EIP)!=C+0xf00: return 'endless'
    return [u.reg_read(r) for r in (UC_X86_REG_EAX,UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP,UC_X86_REG_ESP)],bytes(u.mem_read(D,0x10000)),[a for a in w if not T<=a<T+0x1000]
rnd=random.Random(7); cases=[]
for k in range(300):
    m=bytearray(rnd.randbytes(0x10000)); d=k%40 if k<280 else rnd.randrange(200,900); ad=rnd.sample(range(0,0xfff),d+1); ad=[D+16*a for a in ad]
    for i,a in enumerate(ad): struct.pack_into('<IIII',m,a-D,rnd.getrandbits(32),rnd.getrandbits(32),ad[i+1] if i<d else 0,rnd.getrandbits(32))
    cases.append((bytes(m),ad[0],[rnd.getrandbits(32) for _ in range(7)],ad[-1]))
sh,sc=set(),set(); bad=0
for m,n,r,want in cases:
    a=run(home,m,n,r,sh); c=run(copy,m,n,r,sc); bad+= a!=c or a[0][0]!=want
import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
ins=lambda c:[i.address for i in md.disasm(c,0)]
print('runs',len(cases),'different',bad); print('instructions run: home %d of %d, copy %d of %d'%(len(sh),len(ins(home)),len(sc),len(ins(copy))))
for i in md.disasm(copy,0): print('  +%02x %s %s'%(i.address,i.mnemonic,i.op_str))
L=list(md.disasm(copy,0)); f=0; left=[]
for i in L:   # one mistake per instruction: taken out (filled with nop), and its last byte changed
    for how in ('nop','byte'):
        q=bytearray(copy)
        if how=='nop': q[i.address:i.address+i.size]=b'\x90'*i.size
        else: q[i.address+i.size-1]^=4
        hit=any(run(bytes(q),m,n,r)!=run(home,m,n,r) for m,n,r,_ in cases[:45]); f+=hit
        if not hit: left.append('+%02x %s'%(i.address,how))
print('mistakes found',f,'of',2*len(L),'left',left)
