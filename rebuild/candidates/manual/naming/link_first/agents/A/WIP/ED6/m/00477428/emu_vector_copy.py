"""emu_vector_copy.py OBJ [SYMBOL HOME HOMELEN] : the 95-byte copy of std::vector<float>'s copy constructor in OBJ against Fable.exe's 0x00477428 (56 bytes). The home calls _Vector_base<float>
(0x00450E3A) and __uninitialized_copy (0x0045EFE5); the copy has both expanded. So the home runs with Fable.exe's own code of these two, and only malloc (0x00BFEA0E) and memmove (0x00BFEAE6) are
replaced, for home and copy alike: every call is recorded with its arguments, malloc gives a fresh block (every seventh run: none, only for vectors whose elements then are not copied to address 0 by the
machine; the call is recorded), memmove moves the bytes. Compared after each run: the calls, eax (`this`), esp, ebx esi edi ebp, and all of the memory but the stack below the return.
Sources: empty without storage, empty with storage, 1, 2, 3, 5 and 64 elements, with and without spare room. Then the control: one mistake at each branch, constant and call of the copy.
Needs unicorn and capstone; FABLE_EXE = Fable.exe (only read)."""
import sys,os,struct,random
from unicorn import *; from unicorn.x86_const import *; import capstone
NAME='??0?$vector@MV?$allocator@M@std@@@std@@QAE@ABV01@@Z'; HOME,HLEN=0x477428,56
if len(sys.argv)>2: NAME,HOME,HLEN=sys.argv[2],int(sys.argv[3],16),int(sys.argv[4])
IB=0x400000; MALLOC,MEMMOVE=0xBFEA0E,0xBFEAE6; CAL={'_malloc':MALLOC,'_memmove':MEMMOVE}; MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
def coff(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; nm={}; me=None; i=0
    while i<ns:
        o=ps+18*i; x=b[o:o+8]; x=x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]; nm[i]=x.decode('latin1')
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and c==2 and nm[i]==NAME: me=s
        i+=1+a
    o=20+oh+40*(me-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,o+16); return b[rp:rp+sz],[(r[0],nm[r[1]],r[2]) for r in (struct.unpack_from('<IIH',b,rl+10*k) for k in range(nr))]
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
im=bytearray(struct.unpack_from('<I',exe,pe+24+56)[0])
for i in range(ns): vs,va,rs,ro=struct.unpack_from('<IIII',exe,so+40*i+8); d=exe[ro:ro+min(rs,vs or rs)]; im[va:va+len(d)]=d
cb,rel=coff(sys.argv[1]); AT=0x7000000; code=bytearray(cb)
for o,n,t in rel: assert t==0x14 and n in CAL,(o,n,t); struct.pack_into('<i',code,o,CAL[n]-(AT+o+4))
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(IB,(len(im)+0xfff)&~0xfff); u.mem_write(IB,bytes(im)); u.mem_map(AT,0x1000); DATA,STKB=0x8000000,0x9000000; u.mem_map(DATA,0x10000); u.mem_map(STKB,0x10000)
THIS,SRC,ELEM,HEAP,STK,END=DATA+0x100,DATA+0x200,DATA+0x1000,DATA+0x8000,STKB+0x8000,DATA+0xf00; st={}
rd=lambda a: struct.unpack('<I',u.mem_read(a,4))[0]
def on(u_,a,z,_):
    st['seen'].add(a)
    if a not in (MALLOC,MEMMOVE): return
    sp=u.reg_read(UC_X86_REG_ESP); r,x,y,n=(rd(sp+4*k) for k in range(4))
    if a==MALLOC:
        st['log'].append(('malloc',x)); e=0 if st['fail'] else st['heap']; st['heap']+=(x+31)&~15 if x<0x4000 else 0
    else:
        st['log'].append(('memmove',x,y,n)); e=x
        if x and n<0x4000: u.mem_write(x,bytes(u.mem_read(y,n)))
    u.reg_write(UC_X86_REG_ECX,0xDEAD0001); u.reg_write(UC_X86_REG_EDX,0xDEAD0002); u.reg_write(UC_X86_REG_EAX,e)      # what a call may destroy
    u.reg_write(UC_X86_REG_ESP,sp+4); u.reg_write(UC_X86_REG_EIP,r)
u.hook_add(UC_HOOK_CODE,on); KEEP=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)
KINDS=[(0,0,0),(0,0,1),(0,4,1),(1,1,1),(1,4,1),(2,2,1),(3,8,1),(5,5,1),(64,64,1),(64,70,1)]       # elements, room, has storage
def run(start,kind,seed,fail):
    n,cap,has=kind; r=random.Random(seed*100+n); u.mem_write(DATA,r.randbytes(0x10000)); u.mem_write(STKB,r.randbytes(0x10000)); b=ELEM+16*r.randrange(8) if has else 0
    u.mem_write(SRC,struct.pack('<III',b,b+4*n,b+4*cap)); u.mem_write(STK,struct.pack('<II',END,SRC)); st.update(log=[],seen=set(),heap=HEAP+16*r.randrange(8),fail=fail)
    for q in KEEP: u.reg_write(q,0x11110000+q)
    u.reg_write(UC_X86_REG_ECX,THIS); u.reg_write(UC_X86_REG_EAX,0x7777); u.reg_write(UC_X86_REG_EDX,0x6666); u.reg_write(UC_X86_REG_ESP,STK)
    try: u.emu_start(start,END,count=800); e='ok' if u.reg_read(UC_X86_REG_EIP)==END else 'no end'
    except UcError as x: e='fault'
    return (e,st['log'],u.reg_read(UC_X86_REG_EAX),u.reg_read(UC_X86_REG_ESP)-STK,[u.reg_read(q) for q in KEEP],bytes(u.mem_read(DATA,0x10000)),bytes(u.mem_read(STK+8,0x1000))),st['seen']
def lead(b):
    L={0}
    for i in MD.disasm(bytes(b),0):
        if i.mnemonic[0]=='j': L|={int(i.op_str,16),i.address+i.size}
    return {x for x in L if x<len(b)}
RUNS=[(k,s,s%7==3) for s in range(12) for k in KINDS]
def cmp(c):
    u.mem_write(AT,bytes(c)); u.ctl_flush_tb(); n=0; H=set(); C=set(); w=''
    for k,s,f in RUNS:
        a,x=run(HOME,k,s,f); b,y=run(AT,k,s,f); assert a[0]=='ok' and a[2]==THIS and a[3]==8,a[:4]; n+=1; H|=x; C|={q-AT for q in y}
        if a!=b: w=w or '%d elements: '%k[0]+', '.join(t for t,p,q in zip(('end','calls','eax','esp','kept registers','memory','stack'),a,b) if p!=q)
    return n,H,C,w
n,H,C,w=cmp(code); hl,cl=lead(im[HOME-IB:HOME-IB+HLEN]),lead(cb); print('copy %d home %d bytes: %s, %d runs, blocks run in home and copy %d/%d %d/%d'%(len(cb),HLEN,'DIFFERS '+w if w else 'same',n,len({q-HOME for q in H}&hl),len(hl),len(C&cl),len(cl)))
for a,z in ((0x450E3A,0x34),(0x45EFE5,0x23)): l=lead(im[a-IB:a-IB+z]); print('  the home\'s callee %08x: blocks run %d/%d'%(a,len({q-a for q in H}&l),len(l)))
R={x for o,_,_ in rel for x in range(o,o+4)}; I=list(MD.disasm(bytes(cb),0)); J=[]
for i in I:
    if i.bytes[0]&0xf0==0x70: J.append(('branch',i,i.address))
    d=i.disp_offset if i.disp_offset else 0; m=i.imm_offset if i.imm_offset and i.bytes[0] not in(0xe8,) and i.bytes[0]&0xf0!=0x70 else 0
    for p in (d,m):
        if p and i.address+p not in R: J.append(('constant',i,i.address+p))
    if i.bytes[0]==0xe8: J.append(('call',i,i.address+1))
ok=0
for k,i,p in J:
    c=bytearray(code)
    if k=='branch': c[p]^=1
    elif k=='constant': c[p]^=4
    else: struct.pack_into('<i',c,p,0x401400-(AT+p+4))
    w=cmp(c)[3]; ok+=bool(w); print('  %-8s +%02x %-36s %s'%(k,i.address,i.mnemonic+' '+i.op_str,'found: '+w[:110] if w else 'NOT FOUND'))
print('mistakes found %d of %d'%(ok,len(J)))
