"""emu_sea_overflow.py OBJ : the 231-byte copy of vector<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::_M_insert_overflow in OBJ (row 0x00507070) against Fable.exe's 0x0051C110 (224 bytes).
Everything that the two call runs for real: in the home Fable.exe's own 0x00518C00 (copy of a range), 0x00518C90 (several equal elements), 0x00514160 (vector<long>) and 0x00519EB0 (destruction); in the copy the
same ones, but for several equal elements the __cdecl helper of 57 bytes that stands in the same object. Only the five leaves are replaced, for home and copy alike, and each call is recorded with what it gets:
malloc 0x00BFEA0E, free 0x00BFEA14, memmove 0x00BFEAE6, the copy constructor 0x0099EC30 and the destructor 0x0099EAE0 of CCharString. Compared after each run: the recorded calls in their order, esp, ebx esi edi ebp,
and all memory but the stack below the return address. malloc fails in one run of six (address 0 is mapped, as the null tests of placement new ask for it).
Runs: 0 to 4 elements, every position, 0 to 3 and 5 new elements, at the end or not; the elements hold 0 to 3 numbers. Then the control: one mistake at each branch, constant and call of the copy and of its helper.
Needs unicorn and capstone; FABLE_EXE = Fable.exe (only read)."""
import sys,os,struct,random
from unicorn import *; from unicorn.x86_const import *; import capstone
IB=0x400000; HOME,HLEN=0x51C110,224; MALLOC,FREE,MEMMOVE,SCOPY,SDTOR=0xBFEA0E,0xBFEA14,0xBFEAE6,0x99EC30,0x99EAE0; LEAF={MALLOC,FREE,MEMMOVE,SCOPY,SDTOR}
SEA='UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@'; FILL='??$__uninitialized_fill_n@PA'+SEA; AT=0x7000000; AF=AT+0x800
CAL={'_malloc':MALLOC,'_free':FREE,'??0CCharString@@QAE@ABV0@@Z':SCOPY,'??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z':0x514160}
def target(n):
    if n in CAL: return CAL[n]
    for p,a in ((FILL,AF),('??$__uninitialized_copy@PA'+SEA,0x518C00),('??$__destroy_aux@PA'+SEA,0x519EB0)):
        if n.startswith(p): return a
    raise SystemExit('unknown target '+n)
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
b=open(sys.argv[1],'rb').read(); _,_,_,ps,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st_=ps+18*ns; nm={}; D={}; i=0
while i<ns:
    o=ps+18*i; x=b[o:o+8]; x=x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st_+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]; nm[i]=x.decode('latin1'); v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
    if s>0 and c==2: D[nm[i]]=s
    i+=1+a
def func(p):
    k=[n for n in D if n.startswith(p)]; assert len(k)==1,k; o=20+oh+40*(D[k[0]]-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,o+16); return b[rp:rp+sz],[(r[0],nm[r[1]],r[2]) for r in (struct.unpack_from('<IIH',b,rl+10*q) for q in range(nr))]
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
im=bytearray(struct.unpack_from('<I',exe,pe+24+56)[0])
for i in range(ns): vs,va,rs,ro=struct.unpack_from('<IIII',exe,so+40*i+8); d=exe[ro:ro+min(rs,vs or rs)]; im[va:va+len(d)]=d
PART=[]
for p,at in (('?_M_insert_overflow@?$vector@'+SEA,AT),(FILL,AF)):
    cb,rel=func(p); code=bytearray(cb)
    for o,n,t in rel: assert t==0x14,(o,n,t); struct.pack_into('<i',code,o,target(n)-(at+o+4))
    PART.append((at,cb,code,{x for o,_,_ in rel for x in range(o,o+4)}))
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(IB,(len(im)+0xfff)&~0xfff); u.mem_write(IB,bytes(im)); u.mem_map(AT,0x1000); DATA,STKB=0x8000000,0x9000000; u.mem_map(DATA,0x10000); u.mem_map(STKB,0x10000); u.mem_map(0,0x1000)
THIS,VAL,ELEM,NUM,HEAP,STK,END=DATA+0x100,DATA+0x200,DATA+0x1000,DATA+0x2000,DATA+0x8000,STKB+0x8000,DATA+0xf00; st={}
rd=lambda a: struct.unpack('<I',u.mem_read(a,4))[0]
def on(u_,a,z,_):
    st['seen'].add(a)
    if a not in LEAF: return
    sp=u.reg_read(UC_X86_REG_ESP); cx=u.reg_read(UC_X86_REG_ECX); r,x,y,n=(rd(sp+4*k) for k in range(4)); e=0x55550000; pop=0
    if a==MALLOC: st['log'].append(('malloc',x)); e=0 if st['fail'] else st['heap']; st['heap']+=(x+31)&~15 if x<0x4000 else 0
    elif a==FREE: st['log'].append(('free',x))
    elif a==MEMMOVE:
        st['log'].append(('memmove',x,y,n)); e=x
        if n<0x4000: u.mem_write(x,bytes(u.mem_read(y,n)))
    elif a==SCOPY: st['log'].append(('string copy',cx,x)); u.mem_write(cx,struct.pack('<I',rd(x)^0xA5A5A5A5)); e=cx; pop=4
    else: st['log'].append(('string end',cx))
    u.reg_write(UC_X86_REG_ECX,0xDEAD0001); u.reg_write(UC_X86_REG_EDX,0xDEAD0002); u.reg_write(UC_X86_REG_EAX,e); u.reg_write(UC_X86_REG_ESP,sp+4+pop); u.reg_write(UC_X86_REG_EIP,r)
u.hook_add(UC_HOOK_CODE,on); KEEP=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)
CASES=[(n,p,f,e) for n in range(5) for p in range(n+1) for f in (0,1,2,3,5) for e in ((0,1) if p==n else (0,))]
def run(start,case,seed,fail):
    n,p,f,e=case; r=random.Random(repr((case,seed))); u.mem_write(DATA,r.randbytes(0x10000)); u.mem_write(STKB,r.randbytes(0x10000)); u.mem_write(0,r.randbytes(0x1000)); q=NUM
    for at in [ELEM+16*k for k in range(n)]+[VAL]:
        k=r.choice((0,1,2,3)); c=k+r.choice((0,0,2)); u.mem_write(at,struct.pack('<IIII',r.getrandbits(32),q if c else 0,q+4*k if c else 0,q+4*c if c else 0)); q+=4*c+16
    s=ELEM if n or r.random()<.5 else 0; u.mem_write(THIS,struct.pack('<III',s,s+16*n,s+16*(n+(r.choice((0,1)) if s else 0))))
    u.mem_write(STK,struct.pack('<IIIIII',END,s+16*p,VAL,STKB+0x100,f,e|r.getrandbits(24)<<8)); st.update(log=[],seen=set(),heap=HEAP+16*r.randrange(8),fail=fail)
    for k in KEEP: u.reg_write(k,0x11110000+k)
    u.reg_write(UC_X86_REG_ECX,THIS); u.reg_write(UC_X86_REG_EAX,0x7777); u.reg_write(UC_X86_REG_EDX,0x6666); u.reg_write(UC_X86_REG_ESP,STK)
    try: u.emu_start(start,END,count=6000); w='ok' if u.reg_read(UC_X86_REG_EIP)==END else 'no end'
    except UcError as x: w='fault'
    return (w,st['log'],u.reg_read(UC_X86_REG_ESP)-STK,[u.reg_read(k) for k in KEEP],bytes(u.mem_read(DATA,0x10000)),bytes(u.mem_read(0,0x1000)),bytes(u.mem_read(STK+24,0x1000))),st['seen']
def lead(c):
    L={0}
    for i in MD.disasm(bytes(c),0):
        if i.mnemonic[0]=='j': L|={int(i.op_str,16),i.address+i.size}
    return {x for x in L if x<len(c)}
RUNS=[(c,s,(j+s)%6==5) for s in range(2) for j,c in enumerate(CASES)]; GOLD={}
def cmp(parts,first=False):
    for at,_,code,_ in parts: u.mem_write(at,bytes(code))
    u.ctl_flush_tb(); H=set(); C=set()
    for c,s,f in RUNS:
        if (c,s) not in GOLD: GOLD[c,s]=run(HOME,c,s,f); assert GOLD[c,s][0][0]=='ok' and GOLD[c,s][0][2]==24,(c,f,GOLD[c,s][0][:4])
        a,x=GOLD[c,s]; d,y=run(AT,c,s,f); H|=x; C|=y
        if a!=d: return H,C,'%d elements, place %d, %d new, at the end %d: '%c+', '.join(t for t,p,q in zip(('end','calls','esp','kept registers','memory','memory at 0','stack'),a,d) if p!=q)
    return H,C,''
H,C,w=cmp(PART); B=lambda Z,at,c:(len({q-at for q in Z}&lead(c)),len(lead(c))); h=B(H,HOME,im[HOME-IB:HOME-IB+HLEN]); c=B(C,AT,PART[0][1]); f=B(C,AF,PART[1][1])
print('copy %d home %d bytes: %s, %d runs, blocks run in home and copy %d/%d %d/%d; the copy\'s helper of %d bytes %d/%d'%(len(PART[0][1]),HLEN,'DIFFERS '+w if w else 'same',len(RUNS),*h,*c,len(PART[1][1]),*f))
known=[(AT,AT+0x1000),(HOME,HOME+HLEN),(0x518C00,0x518D20),(0x519EB0,0x519EF0),(0x514160,0x514200),(0x50FA40,0x50FA80)]; print('other code that ran: %s'%sorted({hex(q&~0xf) for q in (H|C)-LEAF if not any(a<=q<z for a,z in known)}))
tot=ok=0
for k,(at,cb,code,R) in enumerate(PART):
    for i in MD.disasm(bytes(cb),0):
        J=[]
        if i.bytes[0]&0xf0==0x70: J.append(('branch',i.address))
        if i.disp_offset and i.address+i.disp_offset not in R: J.append(('constant',i.address+i.disp_offset))
        if i.imm_offset and i.bytes[0]!=0xe8 and i.bytes[0]&0xf0!=0x70 and i.bytes[0]!=0xeb: J.append(('constant',i.address+i.imm_offset))
        if i.bytes[0]==0xe8: J.append(('call',i.address+1))
        for kind,p in J:
            c=bytearray(code)
            if kind=='branch': c[p]^=1
            elif kind=='constant': c[p]^=4
            else: struct.pack_into('<i',c,p,0x401400-(at+p+4))
            w=cmp([(at,cb,c,R) if q==k else PART[q] for q in range(2)])[2]; tot+=1; ok+=bool(w); print('  %-8s +%02x %-36s %s'%(kind,i.address,i.mnemonic+' '+i.op_str,'found: '+w[:120] if w else 'NOT FOUND'),'' if not k else '(helper)')
print('mistakes found %d of %d'%(ok,tot))
