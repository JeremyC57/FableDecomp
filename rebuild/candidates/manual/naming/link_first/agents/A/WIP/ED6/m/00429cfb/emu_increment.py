"""emu_increment.py OBJ : the 62-byte copy of _Rb_tree_iterator<pair<const unsigned long, NUISystem::CUIState>, ..>::operator++ in the object of 0x005FF190 against Fable.exe's 0x00429CFB, which calls _M_increment 0x004292C0
(Fable.exe's own code runs for both). Random binary trees of 1 to 40 nodes with a header; from every node, and from the header. Compared: eax, the whole memory but the stack, esp, ebx esi edi ebp.
Control: one mistake at each conditional jump and each member offset of the copy."""
import sys,os,struct,random
from unicorn import *; from unicorn.x86_const import *; import capstone
b=open(sys.argv[1],'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; me=None; i=0
while i<ns:
    o=ps+18*i; x=b[o:o+8]; x=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
    if s>0 and c==2 and x.startswith('??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState'): me=s
    i+=1+a
o=20+oh+40*(me-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,o+16); CODE=b[rp:rp+sz]; assert nr==0 and sz==62
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; vs,va,rs,ro=struct.unpack_from('<IIII',E,so+8)
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x400000,(va+rs+0xfff)&~0xfff); u.mem_write(0x400000+va,E[ro:ro+rs]); AT,DATA,STK=0x7000000,0x8000000,0x9000000; u.mem_map(AT,0x1000); u.mem_map(DATA,0x4000); u.mem_map(STK,0x4000); u.mem_map(0,0x1000)
HOME=0x429cfb; IT,HEAD,END=DATA+0x10,DATA+0x100,DATA+0x3f00; REG=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP); seen={}
u.hook_add(UC_HOOK_CODE,lambda u_,a,z,_:seen.setdefault('c' if a>=AT else 'h',set()).add(a))
def tree(r,n):
    N=[HEAD+0x40*(i+1) for i in range(n)]; V={a:[1,0,0,0] for a in N}; k=list(range(n)); r.shuffle(k); key=dict(zip(N,k)); root=N[0]; V[root][1]=HEAD
    for a in N[1:]:
        p=root
        while 1:
            s=2 if key[a]<key[p] else 3
            if not V[p][s]: V[p][s]=a; V[a][1]=p; break
            p=V[p][s]
    o=sorted(N,key=key.get); mem=bytearray(0x4000); struct.pack_into('<4I',mem,HEAD-DATA,0,root,o[0],o[-1])
    for a in N: struct.pack_into('<4I',mem,a-DATA,*V[a])
    return mem,o
def run(f,mem,start):
    m=bytearray(mem); struct.pack_into('<I',m,IT-DATA,start); u.mem_write(DATA,bytes(m)); u.mem_write(0,b'\0'*0x1000); sp=STK+0x2000; u.mem_write(sp,struct.pack('<I',END)); u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,IT); u.reg_write(UC_X86_REG_EAX,0x1111); u.reg_write(UC_X86_REG_EDX,0x2222)
    for k,q in enumerate(REG): u.reg_write(q,0x1000+k)
    try: u.emu_start(f,END,count=4000)
    except UcError as e: return ('fault',)
    if u.reg_read(UC_X86_REG_EIP)!=END: return ('no end',)
    return u.reg_read(UC_X86_REG_EAX),u.reg_read(UC_X86_REG_ESP)-sp,[u.reg_read(q) for q in REG],bytes(u.mem_read(DATA,0x4000))
r=random.Random(5); T=[tree(r,n) for n in [1,1,2,2,2,3,3,3,3,4,5,6,7,8]+[r.randrange(9,41) for _ in range(10)]]; W=[(m_,a,w) for m_,o in T for a,w in zip(o,o[1:]+[HEAD])]
def differ(code):
    u.mem_write(AT,b'\xcc'*64); u.mem_write(AT,bytes(code)); u.ctl_remove_cache(AT,AT+0x100); return sum(run(AT,m_,a)!=run(HOME,m_,a) for m_,a,w in W)
d=differ(CODE); ok=sum(struct.unpack_from('<I',run(HOME,m_,a)[3],IT-DATA)[0]==w for m_,a,w in W)
print('runs %d over %d trees: different %d; the home goes to the next node in order, or to the header behind the last one, in %d'%(len(W),len(T),d,ok))
h=sum(run(AT,m_,HEAD)!=run(HOME,m_,HEAD) for m_,o in T); print('from the header (no valid use): different %d of %d'%(h,len(T)))
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); L=list(MD.disasm(CODE,AT)); print('instructions of the copy reached %d of %d'%(len({i.address for i in L}&seen['c']),len(L))); M=[]
for i in L:
    o=i.address-AT
    if i.mnemonic in('je','jne'): M.append((o,i.mnemonic+' turned',[(o,CODE[o]^1)]))
    elif i.size==3 and '+' in i.op_str and CODE[o+2] in (4,8,12): M+=[(o,'offset %x for %x'%(q,CODE[o+2]),[(o+2,q)]) for q in (4,8,12) if q!=CODE[o+2]]
f=0
for o,n_,e in M:
    c=bytearray(CODE)
    for p,q in e: c[p]=q
    k=differ(c); f+=k>0; print('  mistake at +%x %-16s %s'%(o,n_,'found in %d runs'%k if k else 'NOT FOUND'))
print('mistakes found %d of %d'%(f,len(M)))
