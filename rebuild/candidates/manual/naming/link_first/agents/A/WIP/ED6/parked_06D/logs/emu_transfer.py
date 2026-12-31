"""emu_transfer.py OBJ TYPE(K J _N) : the copy of CPersistContext::Transfer<unsigned long | long | bool> in OBJ against its home in Fable.exe (0x00431020, 0x00431102, 0x0043314A).
As emu_transfer_ulong.py of 0x005079C0: the callees are recorded at their entry with everything they receive, and TransferBinaryIn stores a new value as retail's does.
Its `this` is left out of the comparison and recorded separately: that the reader never uses it is shown by running the reader itself with two different ecx (last line).
Then one wrong byte at a time. Needs unicorn and capstone; FABLE_EXE = Fable.exe (only read)."""
import sys,os,struct,random
from unicorn import *; from unicorn.x86_const import *; import capstone
TY=sys.argv[2]; NAME='??$Transfer@%s@CPersistContext@@QAEXAA%s@Z'%(TY,TY); HOME,HLEN,RDR,WRT,SZ={'K':(0x431020,65,0x40F8A0,0x993EB0,4),'J':(0x431102,65,0x40FE60,0x993EB0,4),'_N':(0x43314A,67,0x403EB0,0x993E30,1)}[TY]; IB=0x400000
CAL={'?CheckCRC@CPersistContext@@IAEXPBD@Z':0x404500,('?WriteEBOOL@CDataOutputStream@@QAEX_N@Z' if TY=='_N' else '?WriteSLONG@CDataOutputStream@@QAEXJ@Z'):WRT,'?TransferBinaryIn@?$CPersistTraits@%s@@QAEXAAVCMemoryDataInputStream@@AA%s@Z'%(TY,TY):RDR}
EMPTY=0x122D70E; MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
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
f=0
assert im[EMPTY-IB]==0
cb,rel=coff(sys.argv[1]); AT=0x7000000; code=bytearray(cb)
for o,n,t in rel:
    if t==0x14: struct.pack_into('<i',code,o,CAL[n]-(AT+o+4))
    else: assert t==6 and n.startswith('??_C@_00'),(o,n,t); struct.pack_into('<I',code,o,EMPTY)
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(IB,(len(im)+0xfff)&~0xfff); u.mem_write(IB,bytes(im)); u.mem_map(AT,0x1000); u.mem_map(0x8000000,0x10000); u.mem_map(0x9000000,0x10000)
CTX,VAL,INS,OUTS,STK,END=0x8000100,0x8000200,0x8000300,0x8000400,0x9008000,0x8000f00; st={}
rd=lambda a: struct.unpack('<I',u.mem_read(a,4))[0]
def on(u_,a,z,_):
    st['seen'].add(a)
    if a not in CAL.values(): return
    sp,cx=u.reg_read(UC_X86_REG_ESP),u.reg_read(UC_X86_REG_ECX); r,x,y=rd(sp),rd(sp+4),rd(sp+8)
    if a==RDR: st['log'].append((a,x,y)); u.mem_write(y,struct.pack('<I',st['new'])[:SZ]); n=2
    else: st['log'].append((a,cx,x)); n=1
    for q in (UC_X86_REG_EAX,UC_X86_REG_ECX,UC_X86_REG_EDX): u.reg_write(q,0xDEAD0000+q)       # what a call may destroy
    u.reg_write(UC_X86_REG_ESP,sp+4+4*n); u.reg_write(UC_X86_REG_EIP,r)
u.hook_add(UC_HOOK_CODE,on)
KEEP=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)
def run(start,mode,seed):
    r=random.Random(seed); u.mem_write(0x8000000,bytes(r.randrange(256) for _ in range(0x1000))); u.mem_write(0x9007000,bytes(r.randrange(256) for _ in range(0x2000)))
    u.mem_write(CTX+0x18,struct.pack('<I',mode)); u.mem_write(CTX+0x24,struct.pack('<II',INS,OUTS)); u.mem_write(STK,struct.pack('<II',END,VAL)); st.update(log=[],seen=set(),new=r.randrange(1<<32))
    for q in KEEP: u.reg_write(q,0x11110000+q)
    u.reg_write(UC_X86_REG_ECX,CTX); u.reg_write(UC_X86_REG_EAX,0x7777); u.reg_write(UC_X86_REG_EDX,0x6666); u.reg_write(UC_X86_REG_ESP,STK)
    try: u.emu_start(start,END,count=500); e='ok' if u.reg_read(UC_X86_REG_EIP)==END else 'no end'
    except UcError as x: e='fault'
    return (e,st['log'],u.reg_read(UC_X86_REG_ESP),[u.reg_read(q) for q in KEEP],bytes(u.mem_read(0x8000000,0x1000))),st['seen']
def lead(b):
    I=list(MD.disasm(bytes(b),0)); L={0}
    for i in I:
        if i.mnemonic[0]=='j': L|={int(i.op_str,16),i.address+i.size}
    return {x for x in L if x<len(b)}
RUNS=[(m,s) for s in range(20) for m in (0,1,2,3,4,5)]
def cmp(c):
    u.mem_write(AT,bytes(c)); u.ctl_flush_tb(); n=0; H=set(); C=set(); w=''
    for m,s in RUNS:
        a,x=run(HOME,m,s); b,y=run(AT,m,s); assert a[0]=='ok'; n+=1; H|={q-HOME for q in x}; C|={q-AT for q in y}
        if a!=b: w=w or 'mode %d: %s %s | %s %s'%(m,a[0],[tuple(map(hex,q)) for q in a[1]],b[0],[tuple(map(hex,q)) for q in b[1]])
    return n,H,C,w
n,H,C,w=cmp(code); hl,cl=lead(im[HOME-IB:HOME-IB+HLEN]),lead(cb); print('copy %d home %d bytes: %s, %d runs, blocks run in home and copy %d/%d %d/%d'%(len(cb),HLEN,'DIFFERS '+w if w else 'same',n,len(H&hl),len(hl),len(C&cl),len(cl)))
R={x for o,_,_ in rel for x in range(o,o+4)}; I=list(MD.disasm(bytes(cb),0)); J=[]
for i in I:
    if i.bytes[0]&0xf0==0x70: J.append(('branch',i,i.address))
    if i.bytes[0] in(0x83,0x8b,0x89,0x8d,0x3b,0x39) and i.size in(3,4) and i.address+i.size-1 not in R and(i.disp or i.bytes[0]==0x83): J.append(('constant',i,i.address+i.size-1))
    if i.bytes[0]==0xe8: J.append(('call',i,i.address+1))
ok=0
for k,i,p in J:
    c=bytearray(code)
    if k=='branch': c[p]^=1
    elif k=='constant': c[p]^=4
    else: struct.pack_into('<i',c,p,0x401400-(AT+p+4))
    w=cmp(c)[3]; ok+=bool(w); print('  %-8s +%02x %-32s %s'%(k,i.address,i.mnemonic+' '+i.op_str,'found: '+w[:110] if w else 'NOT FOUND'))
print('mistakes found %d of %d'%(ok,len(J)))

# the real reader of Fable.exe on a stream in memory, with two different `this` (ecx): same stream position, value, stack and kept registers?
def reader(cx,seed,fill):
    r=random.Random(seed); u.mem_write(0x8000000,bytes(0x1000)); u.mem_write(0x9007000,bytes([fill])*0x2000); buf=0x8000800; u.mem_write(buf,bytes(r.randrange(256) for _ in range(64)))
    u.mem_write(INS,struct.pack('<16I',*[r.choice((0,1,4,8,buf,buf+4)) for _ in range(16)])); u.mem_write(VAL,b'\x5a'*8); u.mem_write(STK,struct.pack('<III',END,INS,VAL)); tr=[]
    for q in KEEP: u.reg_write(q,0x11110000+q)
    u.reg_write(UC_X86_REG_ECX,cx); u.reg_write(UC_X86_REG_EAX,0x7777); u.reg_write(UC_X86_REG_EDX,0x6666); u.reg_write(UC_X86_REG_ESP,STK)
    h=u.hook_add(UC_HOOK_CODE,lambda u_,a,z,_:tr.append(a))
    try: u.emu_start(RDR,END,count=3000); e='ok' if u.reg_read(UC_X86_REG_EIP)==END else 'no end'
    except UcError as x: e='fault'
    u.hook_del(h); return e,tr,u.reg_read(UC_X86_REG_ESP),[u.reg_read(q) for q in KEEP],bytes(u.mem_read(0x8000000,0x1000))
same=0; kinds={}
for s in range(200):
    a,b=reader(0x12345678,s,0),reader(0x8000900,s,0); same+=a==b; kinds[a[0]]=kinds.get(a[0],0)+1
print('reader %#x with two different this: %d of 200 runs equal (path, stack, registers, memory); ends %s'%(RDR,same,kinds))
I=[]
for i in MD.disasm(bytes(im[RDR-IB:RDR-IB+0x82]),RDR):
    I.append('%x %s %s'%(i.address,i.mnemonic,i.op_str))
    if i.mnemonic=='mov' and i.op_str.startswith('ecx,'): break
print('reader up to its first write of ecx:',' ; '.join(I[:14]))
