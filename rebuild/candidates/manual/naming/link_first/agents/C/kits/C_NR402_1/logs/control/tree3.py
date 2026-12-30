"""tree3.py EXE OBJ.. : home 0x0059299D (operator++ of the map<long, long> iterator, 17 bytes) and the unused copy of the same name in each landed object, on ordered trees of 1 to 9 nodes, from every
node but the end; eax, the iterator, the kept registers and all node words must be the same. Then the control: one bit changed in every byte of the copy (the offset of a call is a relocation and is left out)."""
import sys,struct,random,hashlib
from unicorn import *
from unicorn.x86_const import *
exe=sys.argv[1]; X=open(exe,'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; B=0x400000; sh=pe+24+struct.unpack_from('<H',X,pe+20)[0]; SEC=[struct.unpack_from('<IIII',X,sh+40*i+8) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
SY='??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ'
for obj in sys.argv[2:]:
    print(obj.split("/")[-1][:8]); seen=set()
    b=open(obj,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; so,n=struct.unpack_from('<II',b,8); oh=struct.unpack_from('<H',b,16)[0]; st=so+18*n; i=0; sym=[]
    while i<n:
        q=b[so+18*i:so+18*i+18]; nm=q[:8].rstrip(b'\0') if q[:4]!=b'\0'*4 else b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0]
        sym.append((nm.decode('latin-1'),struct.unpack_from('<h',q,12)[0],struct.unpack_from('<I',q,8)[0])); sym+=[None]*q[17]; i+=1+q[17]
    sec=[s[1] for s in sym if s and s[0]==SY][0]; h=20+oh+40*(sec-1); size,ptr,rel=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]
    code=bytearray(b[ptr:ptr+size]); R=[struct.unpack_from('<IIH',b,rel+10*k) for k in range(nr)]; AT=0x10000000
    assert nr==0 or nr==1 and sym[R[0][1]][0]=='?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z',(nr,sym[R[0][1]][0])
    o=R[0][0] if nr else -9
    if nr: struct.pack_into('<i',code,o,0x4292C0-(AT+o+4))
    n_=len(code)
    while code[n_-1]==0xcc: n_-=1
    code=code[:n_]; print('copy',n_,'bytes',code.hex(),'sha1',hashlib.sha1(b[ptr:ptr+n_]).hexdigest())
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(B,0x1c00000); [u.mem_write(B+va,X[rp:rp+min(rs,vs)]) for vs,va,rs,rp in SEC]; u.mem_map(AT,0x1000); u.mem_map(0x20000000,0x10000); u.mem_map(0x30000000,0x10000); u.mem_map(0x40000000,0x1000)
    seen=set(); u.hook_add(UC_HOOK_BLOCK,lambda uc,a,s,d:seen.add(a))
    def run(fn,mem,it):
        u.mem_write(0x20000000,mem+bytes(0xf000)); u.mem_write(0x40000000,bytes(0x1000)); u.mem_write(0x30000000,b'\x55'*0x10000); u.mem_write(0x40000000,struct.pack('<III',0x11,it,0x22)); u.mem_write(0x30008000,struct.pack('<I',0x20009000))
        for r in (UC_X86_REG_EAX,UC_X86_REG_EDX): u.reg_write(r,0x77)
        for k,r in enumerate((UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)): u.reg_write(r,0x1000+k)
        u.reg_write(UC_X86_REG_ECX,0x40000004); u.reg_write(UC_X86_REG_ESP,0x30008000)
        try: u.emu_start(fn,0x20009000,count=2000)
        except UcError as e: return ('error',)
        return tuple(u.reg_read(r) for r in (UC_X86_REG_EIP,UC_X86_REG_EAX,UC_X86_REG_ESP,UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP))+(bytes(u.mem_read(0x20000000,0x8000))+bytes(u.mem_read(0x40000000,0x10)),)
    random.seed(1); C=[]
    for t in range(60):
        k=t%9+1; keys=random.sample(range(100),k); N={}; root=None; A=lambda j:0x20000100+0x20*j   # j=0 is the header; the shape is any search tree: the step does not look at the colours
        for j,x in enumerate(keys,1):
            N[j]=[0,None,None,x]
            if root is None: root=j; continue
            c=root
            while 1:
                s=1 if x<N[c][3] else 2
                if N[c][s] is None: N[c][s]=j; N[j][0]=c; break
                c=N[c][s]
        O=sorted(N,key=lambda j:N[j][3]); m=bytearray(0x1000); w=lambda j,*v:struct.pack_into('<IIIIII',m,A(j)-0x20000000,*v)
        w(0,0,A(root),A(O[0]),A(O[-1]),0,0)
        for j,(p,l,r,x) in N.items(): w(j,1,A(p),A(l) if l else 0,A(r) if r else 0,x,x*7)
        C+=[(bytes(m),A(j),A(O[O.index(j)+1]) if j!=O[-1] else A(0)) for j in O]
    HOME=0x59299D; bad=0; hs=set(); cs=set(); u.mem_write(AT,bytes(code)); H=[]
    for m,i,want in C:
        seen.clear(); a=run(HOME,m,i); hs|={x for x in seen if HOME<=x<HOME+17}; seen.clear(); c=run(AT,m,i); cs|=seen; H.append(a); it=struct.unpack_from('<I',a[-1],0x8004)[0]; bad+=a!=c or it!=want or a[1]!=0x40000004
    print('trees 60 runs',len(C),'differ',bad,'blocks run in the home',len(hs),['%x'%x for x in sorted(hs)],'copy',len([x for x in cs if x>>12==AT>>12]))
    f=m_=0; miss=[]
    for p in range(n_):
        if o<=p<o+4: continue
        for bit in range(8):
            z=bytearray(code); z[p]^=1<<bit; u.mem_write(AT,bytes(z)); u.ctl_remove_cache(AT,AT+0x100); m_+=1
            if any(run(AT,q,i)!=a for (q,i,_),a in list(zip(C,H))[:291]): f+=1
            else: miss.append('+%x bit %d'%(p,bit))
    print('one bit changed: found',f,'of',m_,miss)
