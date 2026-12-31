"""emu_conscious.py OBJ D|G : the unused copies of NScript::CIsThingConscious in OBJ (row 0x00D408B0) against their homes in Fable.exe:
D = the destructor (home 0x00EF7AB0), G = the deleting destructor (home 0x00CDDB10).
Every callee is recorded at its entry with what it receives and the whole memory of the object, its thing and its counter at that moment; it then destroys eax, ecx, edx.
Compared: the calls in their order, the returned pointer (G), the stack, the kept registers and all memory at the end.
LEFT OUT of the comparison and counted on its own: the word +0 of the destroyed object after the last member destructor. Retail stores the table of the base class CPredicateBase
(0x012C2FF4) there; the copies do not have that store, so the word keeps the table of CIsThingConscious (0x012C2FE8). The line `word +0` says in how many runs it differs, and that
no other byte does. Then one wrong byte at a time. Needs unicorn and capstone; FABLE_EXE = Fable.exe (only read)."""
import sys,os,struct,random
from unicorn import *; from unicorn.x86_const import *; import capstone
G=sys.argv[2]=='G'; NAME='??_GCIsThingConscious@NScript@@UAEPAXI@Z' if G else '??1CIsThingConscious@NScript@@UAE@XZ'; HOME,HLEN=(0xCDDB10,45) if G else (0xEF7AB0,84); IB=0x400000
T_OWN,T_THING,T_BASE=0x12C2FE8,0x1238C8C,0x12C2FF4; DEL,BASE,THING=0xBFE9BC,0x99A2E0,0x4AA840; DESTROY=0x401400
SYM={'??3@YAXPAX@Z':DEL,'??1CBaseClass@@UAE@XZ':BASE,'??1CScriptThing@@UAE@XZ':THING,'??_7CIsThingConscious@NScript@@6B@':T_OWN,'??_7CScriptThing@@6B@':T_THING}
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
def coff(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; nm={}; me=None; i=0
    while i<ns:
        o=ps+18*i; x=b[o:o+8]; x=x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]; nm[i]=x.decode('latin1')
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and c==2 and nm[i]==NAME: assert v==0; me=s
        i+=1+a
    o=20+oh+40*(me-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,o+16); return b[rp:rp+sz],[(r[0],nm[r[1]],r[2]) for r in (struct.unpack_from('<IIH',b,rl+10*k) for k in range(nr))]
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
im=bytearray(struct.unpack_from('<I',exe,pe+24+56)[0])
for i in range(ns): vs,va,rs,ro=struct.unpack_from('<IIII',exe,so+40*i+8); d=exe[ro:ro+min(rs,vs or rs)]; im[va:va+len(d)]=d
cb,rel=coff(sys.argv[1]); cb=cb.rstrip(b'\xcc\x90') if not G else cb; AT=0x7000000; code=bytearray(cb)
for o,n,t in rel: struct.pack_into('<I',code,o,(SYM[n]-(AT+o+4))&0xffffffff if t==0x14 else SYM[n])
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(IB,(len(im)+0xfff)&~0xfff); u.mem_write(IB,bytes(im)); u.mem_map(AT,0x1000); u.mem_map(0x8000000,0x10000); u.mem_map(0x9000000,0x10000)
OBJ,DATA,INFO,STK,END=0x8000200,0x8000300,0x8000400,0x9008000,0x8000f00; st={}; CAL=(DEL,BASE,THING,DESTROY)
rd=lambda a: struct.unpack('<I',u.mem_read(a,4))[0]
def on(u_,a,z,_):
    st['seen'].add(a)
    if a not in CAL: return
    sp,cx=u.reg_read(UC_X86_REG_ESP),u.reg_read(UC_X86_REG_ECX); r=rd(sp); w0=rd(OBJ); mem=bytes(u.mem_read(0x8000000,0x1000))
    if G and a==DEL: st['w0'].append(w0); mem=mem[:0x200]+b'....'+mem[0x204:]          # the word +0 after the members are gone: counted, not compared
    st['log'].append((a,rd(sp+4) if a==DEL else cx,mem))
    if a==THING: u.mem_write(OBJ+8,bytes(8))                                              # what the real one leaves: both pointers zero
    for q in (UC_X86_REG_EAX,UC_X86_REG_ECX,UC_X86_REG_EDX): u.reg_write(q,0xDEAD0000+q)
    u.reg_write(UC_X86_REG_ESP,sp+4); u.reg_write(UC_X86_REG_EIP,r)
u.hook_add(UC_HOOK_CODE,on); KEEP=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)
def run(start,count,flags,seed):
    r=random.Random(seed); u.mem_write(0x8000000,bytes(r.randrange(256) for _ in range(0x1000))); u.mem_write(0x9007000,bytes(r.randrange(256) for _ in range(0x2000)))
    u.mem_write(OBJ+4,struct.pack('<III',0x5555,DATA,INFO if count is not None else 0)); u.mem_write(INFO,struct.pack('<III',(count or 0)&0xffffffff,DESTROY,DATA)); u.mem_write(STK,struct.pack('<II',END,flags)); st.update(log=[],seen=set(),w0=[])
    for q in KEEP: u.reg_write(q,0x11110000+q)
    u.reg_write(UC_X86_REG_ECX,OBJ); u.reg_write(UC_X86_REG_EAX,0x7777); u.reg_write(UC_X86_REG_EDX,0x6666); u.reg_write(UC_X86_REG_ESP,STK)
    try: u.emu_start(start,END,count=500); e='ok' if u.reg_read(UC_X86_REG_EIP)==END else 'no end'
    except UcError as x: e='fault'
    m=bytes(u.mem_read(0x8000000,0x1000)); w=[struct.unpack('<I',m[0x200:0x204])[0]]+st['w0']
    return (e,st['log'],u.reg_read(UC_X86_REG_ESP),u.reg_read(UC_X86_REG_EAX) if G else 0,[u.reg_read(q) for q in KEEP],m[:0x200]+m[0x204:]),st['seen'],w
def lead(b):
    L={0}
    for i in MD.disasm(bytes(b),0):
        if i.mnemonic[0]=='j':
            if i.bytes[0]&0xf0==0x70: L|={int(i.op_str,16),i.address+i.size}
    return {x for x in L if x<len(b)}
RUNS=[(c,f,s) for s in range(10) for c in (None,1,2,77,0) for f in ((0,1,2,3,4,6,0x100) if G else (0,))]
def cmp(c):
    u.mem_write(AT,bytes(c)); u.ctl_flush_tb(); n=0; H=set(); C=set(); w=''; W={}
    for q in RUNS:
        a,x,p=run(HOME,*q); b,y,r=run(AT,*q); assert a[0]=='ok'; n+=1; H|={z-HOME for z in x}; C|={z-AT for z in y}
        k=('retail',*map(hex,p),'copy',*map(hex,r)); W[k]=W.get(k,0)+1
        if a!=b or set(r)-{T_OWN}: w=w or 'count %s flags %d: %s %s | %s %s'%(q[0],q[1],a[0],[(hex(z[0]),hex(z[1])) for z in a[1]],b[0],[(hex(z[0]),hex(z[1])) for z in b[1]])
    return n,H,C,w,W
print('%s, home %#x\nCOMPARED: how the run ends; each call in its order with its argument (object or freed pointer) and the 0x1000 bytes that hold object, thing and counter at that moment; the same 0x1000 bytes at the end; esp, ebx, esi, edi, ebp%s.'%(NAME,HOME,'; eax (the returned object)' if G else ''))
print('LEFT OUT: 1. the word +0 of the destroyed object at the end%s (counted below as "word +0"); 2. %secx, edx and the flags at the end, which the caller may not rely on; 3. the stack below esp; 4. the path inside the function.'%(' and at the call of operator delete' if G else '','' if G else 'eax, '))
n,H,C,w,W=cmp(code); hl,cl=lead(im[HOME-IB:HOME-IB+HLEN]),lead(cb); print('copy %d home %d bytes: %s, %d runs, blocks run in home and copy %d/%d %d/%d'%(len(cb),HLEN,'DIFFERS '+w if w else 'same',n,len(H&hl),len(hl),len(C&cl),len(cl)))
for k,v in W.items(): print('  word +0 at the end%s, %d runs: %s'%(' and at each call of operator delete' if G else '',v,' '.join(k)))
R={x for o,_,_ in rel for x in range(o,o+4)}; J=[]
for i in MD.disasm(bytes(cb),0):
    b0=i.bytes[0]
    if b0&0xf0==0x70: J.append(('branch',i,i.address))
    elif b0 in (0xe8,0xe9): J.append(('call',i,i.address+1))
    elif b0==0xf6 or b0==0xc7 and i.disp or b0 in (0x83,0xc2) or b0 in (0x8b,0x89,0x8d,0xff) and i.disp:
        q=i.address+(2 if b0 in(0xc7,0xc2) else i.size-1); q=i.address+1 if b0==0xc2 else q; assert q not in R; J.append(('constant',i,q))
    if b0==0xc7:
        q=i.address+i.size-4; J.append(('value' if q not in R else 'table',i,q))
ok=0
for k,i,p in J:
    c=bytearray(code)
    if k=='branch': c[p]^=1
    elif k in('constant','value','table'): c[p]^=4
    else: struct.pack_into('<i',c,p,0x401500-(AT+p+4))
    w=cmp(c)[3]; ok+=bool(w); print('  %-8s +%02x %-40s %s'%(k,i.address,i.mnemonic+' '+i.op_str,'found: '+w[:150] if w else 'NOT FOUND'))
print('mistakes found %d of %d'%(ok,len(J)))
