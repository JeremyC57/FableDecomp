"""emu_transfer_ulong.py OBJ : the copy of CPersistContext::Transfer<unsigned long> in OBJ against retail 0x00431020. emu_valid.py (persist:4) does not compare the value handed to
WriteSLONG (0x00993EB0 passes a pointer to its stack word on), so here the three callees are recorded at their entry with everything they receive, and TransferBinaryIn stores a value as
retail's does. Its `this` is left out of the comparison: 0x0040F8A0 begins with `mov ecx,[esp+4]` and never reads ecx (checked below). Then the mistakes of emu_valid.py's control.
Needs unicorn and capstone; FABLE_EXE = Fable.exe (only read)."""
import sys,os,struct,random
from unicorn import *; from unicorn.x86_const import *; import capstone
NAME='??$Transfer@K@CPersistContext@@QAEXAAK@Z'; HOME,HLEN=0x431020,65; IB=0x400000
CAL={'?CheckCRC@CPersistContext@@IAEXPBD@Z':0x404500,'?WriteSLONG@CDataOutputStream@@QAEXJ@Z':0x993EB0,'?TransferBinaryIn@?$CPersistTraits@K@@QAEXAAVCMemoryDataInputStream@@AAK@Z':0x40F8A0}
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
f=next(MD.disasm(bytes(im[0x40F8A0-IB:0x40F8B0-IB]),0x40F8A0)); assert (f.mnemonic,f.op_str)==('mov','ecx, dword ptr [esp + 4]')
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
    if a==0x40F8A0: st['log'].append((a,x,y)); u.mem_write(y,struct.pack('<I',st['new'])); n=2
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
