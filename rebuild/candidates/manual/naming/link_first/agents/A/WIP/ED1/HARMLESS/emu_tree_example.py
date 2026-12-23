"""tree.py : the copy of operator[] (home 00ad6740) in 00aca830 against retail, on real trees that retail's own function has built (keys 0..3 x 0..3, so equal first
keys are common), each with info = 0 as the code has it and with an info pointer (count 1 and 2) written into the temporary right after insert_unique returns. Then every mistake of the control."""
import sys; sys.argv=['x']; sys.path.insert(0,'.')
import hemu as HM; from hemu import *
from unicorn import *; from unicorn.x86_const import *
OBJ='../k/dx/00aca830/00aca830.obj'; HOB='../k/gate/K3_6/n/00ad6740.obj'; PT='??A?$map@U?$pair@JJ'
F=funcs(OBJ); n=next(x for x in F if PT in x); cb=bytes(F[n][0]); rel={x[0] for x in F[n][1]}; I=list(em.MD.disasm(cb,0))
em.Emu.stop=lambda *a: None   # the emulator's own stop at malloc and delete is replaced by the hooks below
E=E_(); u=E.u; e,end,unk=E.link(OBJ,n); print('unknown names',unk)
code=bytes(u.mem_read(e,len(cb))); HEAP=em.HEAP; STK=em.STK; ARE=em.ARE; MAL,DEL=0xbfea0e,0xbfe9bc; HOME=0xad6740; FN=0x7fff1000
INFO=ARE+0x1000; KEY=ARE+0x100; MAP=ARE+0x200; HDR=ARE+0x300; OBJP=ARE+0x2000
st={}
def rd(a): return struct.unpack('<I',u.mem_read(a,4))[0]
def wd(a,v): u.mem_write(a,struct.pack('<I',v&0xffffffff))
def ret(v=None):
    sp=u.reg_read(UC_X86_REG_ESP); 
    if v is not None: u.reg_write(UC_X86_REG_EAX,v)
    a=rd(sp); u.reg_write(UC_X86_REG_ESP,sp+4); u.reg_write(UC_X86_REG_EIP,a)
def onmal(u_,a,z,_):
    if a==MAL: p=st['top']; st['top']+=(rd(u.reg_read(UC_X86_REG_ESP)+4)+15)&~15; st['log'].append(('malloc',)); ret(p)
    elif a==DEL: st['log'].append(('delete',rd(u.reg_read(UC_X86_REG_ESP)+4))); ret()
    elif a==FN: st['log'].append(('deleter',u.reg_read(UC_X86_REG_ECX),rd(INFO))); ret()
def oninj(u_,a,z,_):
    st['blk'].add(a)
    if a in(0xad679e,e+0x61) and st['cnt'] is not None:
        sp=u.reg_read(UC_X86_REG_ESP); assert a!=0xad679e or rd(sp+0x18)==0
        if a==0xad679e: st['zero']+=1
        wd(INFO,st['cnt']); wd(INFO+4,FN); wd(INFO+8,OBJP); wd(sp+0x18,INFO)
    elif a==0xad679e: st['zero']+=(rd(u.reg_read(UC_X86_REG_ESP)+0x18)==0); st['ins']+=1
u.mem_map(0x7fff0000,0x2000) if not any(b<=0x7fff0000<=c for b,c,_ in u.mem_regions()) else None
u.mem_write(0x7fff0000,b'\xf4'*0x10); u.mem_write(FN,b'\xc3')
for a in(MAL,DEL,FN): u.hook_add(UC_HOOK_CODE,onmal,begin=a,end=a)
u.hook_add(UC_HOOK_CODE,oninj,begin=HOME,end=HOME+136); u.hook_add(UC_HOOK_CODE,oninj,begin=e,end=e+len(cb)-1)
def call(f,key,cnt=None):
    st.update(log=[],cnt=cnt); wd(KEY,key[0]); wd(KEY+4,key[1]); u.mem_write(STK+0x20000,b'\xcc'*0x1000); sp=STK+0x21000; wd(sp,0x7fff0000); wd(sp+4,KEY)
    R={UC_X86_REG_ESP:sp,UC_X86_REG_ECX:MAP,UC_X86_REG_EBX:0x11,UC_X86_REG_ESI:0x22,UC_X86_REG_EDI:0x33,UC_X86_REG_EBP:0x44}
    for r,v in R.items(): u.reg_write(r,v)
    try: u.emu_start(f,0x7fff0000,count=20000)
    except UcError as x: return 'fault %s'%x
    if u.reg_read(UC_X86_REG_EIP)!=0x7fff0000: return 'no end'
    return (u.reg_read(UC_X86_REG_EAX),u.reg_read(UC_X86_REG_ESP)-sp,tuple(u.reg_read(r) for r in(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)),tuple(st['log']))
def snap(): return bytes(u.mem_read(ARE,0x3000)),bytes(u.mem_read(HEAP,0x1000)),st['top']
def back(s): u.mem_write(ARE,s[0]); u.mem_write(HEAP,s[1]); st['top']=s[2]
st.update(blk=set(),zero=0,ins=0,top=HEAP); r=random.Random(1); C=[]
u.mem_write(ARE,b'\0'*0x3000); u.mem_write(HEAP,b'\0'*0x1000)
for t in range(40):
    u.mem_write(ARE,b'\0'*0x3000); u.mem_write(HEAP,b'\0'*0x1000); st['top']=HEAP; wd(MAP,HDR); wd(HDR+8,HDR); wd(HDR+12,HDR)
    for _ in range(r.randrange(0,14)): x=call(HOME,(r.randrange(-1,4),r.randrange(-1,4))); assert not isinstance(x,str),x
    s=snap()
    for key in [(a,b) for a in range(-1,4) for b in range(-1,4)]:
        for cnt in(None,1,2): back(s); x=call(HOME,key,cnt); C.append((s,key,cnt,x,snap()))
print(len(C),'runs; retail inserted without injection',st['ins'],', info slot 0 after insert_unique in',st['zero'],'of all inserting runs'); print(collections.Counter(str(c[3][3])[:60] for c in C).most_common(6))
def cmpall():
    bad=0; first=''
    for s,key,cnt,x,m in C:
        back(s); y=call(e,key,cnt)
        if y!=x or snap()!=m: bad+=1; first=first or 'key %s info %s: retail %s copy %s'%(key,cnt,str(x)[:60],str(y)[:60]) if y!=x else 'memory'
    return bad,first
st['blk']=set(); b=cmpall(); B=st['blk']; L=em.leaders(cb,len(cb)); print('copy as it is: differing runs',b,'; blocks of the copy reached %d of %d'%(len({x for x in L if e+x in B}),len(L)))
J=[('branch',i.address,i) for i in I if i.bytes[0]&0xf0==0x70]+[('constant',i.address+i.size-1,i) for i in I if i.bytes[0] in(0x83,0x8b,0x89) and i.size==3 and i.address+i.size-4 not in rel]+[('call',i.address+1,i) for i in I if i.bytes[0]==0xe8]
for kind,p,i in J:
    if kind=='call': u.mem_write(e+p,struct.pack('<I',(0x401400-(e+p+4))&0xffffffff))
    else: u.mem_write(e+p,bytes([code[p]^(1 if kind=='branch' else 4)]))
    u.ctl_flush_tb(); print(kind,'%02x'%i.address,i.mnemonic,i.op_str,'->',*cmpall(),flush=True); u.mem_write(e,code); u.ctl_flush_tb()
print('control end, copy again',cmpall())
