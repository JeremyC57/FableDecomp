"""emu_equal.py OBJDIR ROW.. : copies of CBasicString<char>::operator==(const CBasicString&) in the rows' objects against retail 0x004A93C0. Compare 0x00411570 is a stand-in that notes its two arguments and
gives a chosen value. Compared: the bool (al), esp, ebx esi edi ebp, all data memory and the notes (for one text on both sides the call may be missing). The object is laid out as the home reads it: text at +0, length at +4. Needs unicorn and capstone; FABLE_EXE is only read."""
import sys,os,struct,random,hashlib
from unicorn import *; from unicorn.x86_const import *; import capstone
NAME='??8?$CBasicString@D@@QBE_NABV0@@Z'; HOME,HLEN,CMPF=0x4A93C0,34,0x411570; IB=0x400000; MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def coff(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; nm={}; me=None; i=0
    while i<ns:
        o=ps+18*i; x=b[o:o+8]; x=x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]; nm[i]=x.decode('latin1')
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s>0 and c==2 and nm[i]==NAME: me=s
        i+=1+a
    o=20+oh+40*(me-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,o+16); return b[rp:rp+sz],[(r[0],nm[r[1]],r[2]) for r in (struct.unpack_from('<IIH',b,rl+10*k) for k in range(nr))]
exe=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]; im=bytearray(struct.unpack_from('<I',exe,pe+24+56)[0])
for i in range(ns): vs,va,rs,ro=struct.unpack_from('<IIII',exe,so+40*i+8); d=exe[ro:ro+min(rs,vs or rs)]; im[va:va+len(d)]=d
AT=0x7000000; u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(IB,(len(im)+0xfff)&~0xfff); u.mem_write(IB,bytes(im)); u.mem_map(AT,0x1000); u.mem_map(0x8000000,0x10000); u.mem_map(0x9000000,0x10000)
A,B,DA,DB,STK,END=0x8000100,0x8000180,0x8000200,0x8000280,0x9008000,0x8000f00; st={}
def on(u_,a,z,_):
    st['seen'].add(a)
    if a==CMPF:
        sp=u.reg_read(UC_X86_REG_ESP); r=struct.unpack('<I',u.mem_read(sp,4))[0]; st['log'].append((u.reg_read(UC_X86_REG_ECX),u.reg_read(UC_X86_REG_EDX))); u.reg_write(UC_X86_REG_EAX,st['give']&0xffffffff)
        u.reg_write(UC_X86_REG_ECX,0xDEAD0001); u.reg_write(UC_X86_REG_EDX,0xDEAD0002); u.reg_write(UC_X86_REG_ESP,sp+4); u.reg_write(UC_X86_REG_EIP,r)
u.hook_add(UC_HOOK_CODE,on); KEEP=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)
# the object is {text, length}, as the home reads it. case: two texts, one text in two objects, one object; lengths equal; what Compare gives (0 when both sides are one text)
CASES=[(k,l,g,s) for s in range(6) for k in('two','data') for l in(0,1) for g in(0,1,-1,256,-256) if k=='two' or(l and g==0)]+[('self',1,0,s) for s in range(6)]
def run(start,c):
    k,l,g,s=c; r=random.Random(s*1000+7); u.mem_write(0x8000000,bytes(r.randrange(256) for _ in range(0x1000))); u.mem_write(0x9007000,bytes(r.randrange(256) for _ in range(0x2000)))
    n=r.randrange(1,1<<30); other=A if k=='self' else B
    u.mem_write(B,struct.pack('<II',0x8000500 if k=='two' else 0x8000400,n+(0 if l else r.choice((1,-1,1<<20))))); u.mem_write(A,struct.pack('<II',0x8000400,n)); u.mem_write(STK,struct.pack('<II',END,other)); st.update(log=[],seen=set(),give=g)
    for q in KEEP: u.reg_write(q,0x11110000+q)
    for q,v in((UC_X86_REG_ECX,A),(UC_X86_REG_EAX,0x7777),(UC_X86_REG_EDX,0x6666),(UC_X86_REG_ESP,STK)): u.reg_write(q,v)
    try: u.emu_start(start,END,count=300); e='ok' if u.reg_read(UC_X86_REG_EIP)==END else 'no end'
    except UcError: e='fault'
    return (e,u.reg_read(UC_X86_REG_EAX)&255,u.reg_read(UC_X86_REG_ESP),[u.reg_read(q) for q in KEEP],bytes(u.mem_read(0x8000000,0x1000)),st['log'] if k=='two' else 0),st['seen']
def lead(b):
    L={0}
    for i in MD.disasm(bytes(b),0):
        if i.mnemonic[0]=='j': L|={int(i.op_str,16),i.address+i.size}
    return {x for x in L if x<len(b)}
def cmp(start):
    H=set(); C=set(); w=''
    for c in CASES:
        a,x=run(HOME,c); b,y=run(start,c); assert a[0]=='ok',c; H|={q-HOME for q in x}; C|={q-start for q in y}
        if a!=b: w=w or '%s: %s | %s'%(c,(a[0],a[1],a[5]),(b[0],b[1],b[5]))
    return H,C,w
def put(code): u.mem_write(AT,bytes(code)+b'\xcc'*(0x200-len(code))); u.ctl_flush_tb()
def mistakes(code,rel):
    R={x for o in rel for x in range(o,o+4)}; out=[]
    for i in MD.disasm(bytes(code),0):
        c=bytearray(code); p=i.address
        if i.bytes[0]&0xf0==0x70: c[p]^=1; out.append(('branch',i,c))
        elif i.bytes[0] in(0x8b,0x3b) and i.bytes[1]>>6==1 and p+i.size-1 not in R: c[p+i.size-1]^=4; out.append(('offset',i,c))
        elif i.mnemonic in('sbb','inc'): c[p:p+i.size]=b'\x90'*i.size; out.append(('no '+i.mnemonic,i,c))
        elif i.bytes[0] in(0xb0,) : c[p+1]^=1; out.append(('value',i,c))
        elif i.bytes[:2]==b'\x32\xc0': c[p:p+2]=b'\xb0\x01'; out.append(('value',i,c))
        elif i.bytes[0]==0xc2: c[p+1]^=4; out.append(('ret',i,c))
    return out
im_h=im[HOME-IB:HOME-IB+HLEN]; done={}
for a in sys.argv[2:]:
    b,rel=coff(sys.argv[1]+'/%s.obj'%a); assert all(t==0x14 and n=='?Compare@?$CBasicString@D@@KIJPBD0@Z' for _,n,t in rel),rel
    code=bytearray(b)
    for o,_,_ in rel: struct.pack_into('<i',code,o,CMPF-(AT+o+4))
    h=hashlib.sha1(b).hexdigest()
    if h not in done:
        put(code); H,C,w=cmp(AT); hl,cl=lead(im_h),lead(b); M=mistakes(code,[o for o,_,_ in rel]); miss=[]
        for k,i,c in M:
            put(c)
            if not cmp(AT)[2]: miss.append('%s at +%02x %s %s'%(k,i.address,i.mnemonic,i.op_str))
        done[h]='%s, %d runs, blocks run in home and copy %d/%d %d/%d, mistakes found %d/%d%s'%('DIFFERS '+w if w else 'same behaviour',len(CASES),len(H&hl),len(hl),len(C&cl),len(cl),len(M)-len(miss),len(M),' NOT FOUND: '+'; '.join(miss) if miss else '')
    print('0x%s %d bytes (home %d) sha1 %s: %s'%(a.upper(),len(b),HLEN,h,done[h]))
