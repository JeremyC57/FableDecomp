"""emu_animassign.py --exe Fable.exe --repo REPO OBJ.. : directed test of the copies of CAnimationEntry::operator= (home 0x00471A09) in the landed objects OBJ.
emu_valid.py has no memory mode for this function, so the memory is made here: CAnimationEntry {BankIndex, AnimName, GroupName, Components}; Components is 0, shared
by both objects, or two objects {vtable, count}; a count of 1 releases; one run in twenty assigns an object to itself. Needs python3 with unicorn and capstone.
Retail's image is mapped read-only, so every callee of retail runs as it is; malloc, free, operator new/delete and the deleter are hooks that write a log.
A name of the object goes to retail's address when the repository's tables bind it to one address, else to the object's own section.
Compared: return value, esp, ebx esi edi ebp, the log, all memory. Control: one mistake at every place of the copy (a constant, a branch, a call, an instruction blanked)."""
import sys,struct,random,re,collections
from unicorn import *; from unicorn.x86_const import *
import capstone
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
ARG=sys.argv[1:]; EXE=open(ARG[ARG.index('--exe')+1],'rb').read(); IB=0x400000
MAL,FREE,NEW,DEL=0xbfea0e,0xbfea14,0xbfea08,0xbfe9bc
C,ST,A,H,X=0x20000000,0x30000000,0x40000000,0x50000000,0x7fff0000; AZ=0x4000; HZ=0x4000
def maps():
    N=collections.defaultdict(set); R=ARG[ARG.index('--repo')+1]+'/rebuild/oracles/'
    for l in open(R+'reloc_bindings.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[1]): N[q[0]].add(int(q[1],16))
    for l in open(R+'self_symbols.tsv',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('[0-9a-f]{8}',q[0]): N[q[1]].add(int(q[0],16))
    M={n:min(a) for n,a in N.items() if len(a)==1}; M.update({'_malloc':MAL,'_free':FREE,'??2@YAPAXI@Z':NEW,'??3@YAXPAX@Z':DEL}); return M
class Obj:
    def __init__(s,p):
        b=s.b=open(p,'rb').read(); _,n,_,ps,ns,oh,_=struct.unpack('<HHIIIHH',b[:20]); st=ps+18*ns; s.S=[]; s.sec=[struct.unpack_from('<IIIIIIHHI',b,20+oh+40*i+8) for i in range(n)]
        i=0
        while i<ns:
            q=b[ps+18*i:ps+18*i+18]; nm=(b[st+struct.unpack_from('<I',q,4)[0]:].split(b'\0')[0] if q[:4]==b'\0'*4 else q[:8].rstrip(b'\0')).decode('latin1'); v,sc,ty,cl,ax=struct.unpack_from('<IhHBB',q,8)
            s.S.append((nm,v,sc,cl)); s.S+= [None]*ax; i+=1+ax
        s.ext={q[0]:(q[2],q[1]) for q in s.S if q and q[3]==2 and q[2]>0}
    def data(s,k): q=s.sec[k-1]; return s.b[q[3]:q[3]+q[2]]
    def rel(s,k): q=s.sec[k-1]; return [struct.unpack_from('<IIH',s.b,q[4]+10*i) for i in range(q[6])]
u=Uc(UC_ARCH_X86,UC_MODE_32); pe=struct.unpack_from('<I',EXE,60)[0]; isz=(struct.unpack_from('<I',EXE,pe+24+56)[0]+0xfff)&~0xfff
u.mem_map(IB,isz,UC_PROT_READ|UC_PROT_EXEC); so=pe+24+struct.unpack_from('<H',EXE,pe+20)[0]
for i in range(struct.unpack_from('<H',EXE,pe+6)[0]):
    vs,va,rs,rp=struct.unpack_from('<IIII',EXE,so+40*i+8); u.mem_write(IB+va,EXE[rp:rp+min(rs,vs or rs)])
u.mem_map(C,0x10000); u.mem_map(ST,0x3000,UC_PROT_READ|UC_PROT_WRITE); u.mem_map(A,AZ,UC_PROT_READ|UC_PROT_WRITE); u.mem_map(H,HZ,UC_PROT_READ|UC_PROT_WRITE); u.mem_map(X,0x1000)
rd=lambda a: struct.unpack('<I',u.mem_read(a,4))[0]
w32=lambda *v: struct.pack('<%dI'%len(v),*[x&0xffffffff for x in v])
SENT,DELR=X,X+0x100; log=[]; T_={}; blk=set()
def hook(u_,a,z,_):
    sp=u.reg_read(UC_X86_REG_ESP); r,x=struct.unpack('<II',u.mem_read(sp,8)); eax=0xabab0001
    if a in(MAL,NEW):
        if T_.get('null'): eax=0
        else: eax=T_['top']; T_['top']+=(x+31)&~15
        log.append(('new',x))
    elif a in(FREE,DEL): log.append(('free' if a==FREE else 'delete',x)); 
    elif a==DELR: log.append(('deleter',u.reg_read(UC_X86_REG_ECX)))
    else: log.append(('other',))
    for g,v in((UC_X86_REG_EAX,eax),(UC_X86_REG_ECX,0x99aabbcc),(UC_X86_REG_EDX,0xddeeff11)): u.reg_write(g,v)
    u.reg_write(UC_X86_REG_ESP,sp+4); u.reg_write(UC_X86_REG_EIP,r)
for a in(MAL,FREE,NEW,DEL,DELR,0x401400): u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
u.hook_add(UC_HOOK_CODE,lambda u_,a,z,_: blk.add(a),begin=C,end=C+0xffff)
def blkhome(h,n): u.hook_add(UC_HOOK_CODE,lambda u_,a,z,_: blk.add(a),begin=h,end=h+n-1)
def run(f,t,ret):
    """t: dict mem [(addr, bytes)], ecx, edx, args, null"""
    log.clear(); T_.clear(); T_.update(top=H+0x1000,null=t.get('null')); u.mem_write(A,b'\xcd'*AZ); u.mem_write(H,b'\xcd'*HZ); u.mem_write(ST,b'\xcc'*0x3000)
    for a,b in t['mem']: u.mem_write(a,b)
    sp=ST+0x2000; u.mem_write(sp,w32(SENT,*t['args']))
    for g,v in((UC_X86_REG_ESP,sp),(UC_X86_REG_ECX,t['ecx']),(UC_X86_REG_EDX,t.get('edx',7)),(UC_X86_REG_EAX,0x1234),(UC_X86_REG_EBX,0x11),(UC_X86_REG_ESI,0x12),(UC_X86_REG_EDI,0x13),(UC_X86_REG_EBP,0x14),(UC_X86_REG_EFLAGS,2)): u.reg_write(g,v)
    try: u.emu_start(f,SENT,count=6000)
    except UcError as e: return ('fault',)
    if u.reg_read(UC_X86_REG_EIP)!=SENT: return ('no end',)
    return (u.reg_read(UC_X86_REG_EAX) if ret else 0,u.reg_read(UC_X86_REG_ESP)-sp,tuple(u.reg_read(g) for g in(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)),tuple(log),bytes(u.mem_read(A,AZ)),bytes(u.mem_read(H,HZ)))
def link(o,name,M):
    at=[C]; pl={}; todo=[]; own=[]; far=[]
    def put(k):
        if k in pl: return pl[k]
        d=bytearray(o.data(k)); a=pl[k]=at[0]; at[0]=(a+len(d)+47)&~15; assert at[0]<C+0xf000; todo.append((k,a,d)); return a
    sc,v=o.ext[name]; e=put(sc)+v; first=True
    while todo:
        k,a,d=todo.pop()
        for ra,si,ty in o.rel(k):
            n,tv,ts,cl=o.S[si]; ad=struct.unpack_from('<I',d,ra)[0]
            if n in M: t=M[n]; far.append(n)
            elif ts>0: t=put(ts)+tv; own.append(n)
            else: raise SystemExit('no address: '+n)
            struct.pack_into('<I',d,ra,(t+ad-(a+ra+4) if ty==20 else t+ad)&0xffffffff)
        u.mem_write(a,bytes(d))
    q=min([x[1] for x in o.S if x and x[2]==sc and x[1]>v and x[3] in(2,3)]+[len(o.data(sc))]); return e,q-v,sorted(set(own)),sorted(set(far))
def leaders(code):
    L={0}
    for i in MD.disasm(code,0):
        if i.group(capstone.CS_GRP_JUMP) and i.operands[0].type==capstone.x86.X86_OP_IMM:
            L.add(i.operands[0].imm); 
            if i.mnemonic!='jmp': L.add(i.address+i.size)
    return {x for x in L if x<len(code)}
def places(code,rel):
    J=[]
    for i in MD.disasm(code,0):
        a,z=i.address,i.size; B=code[a:a+z]; near=any(a<=r<a+z for r in rel)
        if B[0]&0xf0==0x70 or(B[0]==0x0f and B[1]&0xf0==0x80): k=0 if B[0]!=0x0f else 1; J.append(('branch',a,B[:k]+bytes([B[k]^1])+B[k+1:],i)); continue
        if B[0]==0xe8: J.append(('call',a,B[:1]+w32(0x401400-(C+a+5)),i)); continue
        if not near:
            if i.disp_size: k=i.disp_offset; J.append(('constant',a,B[:k]+bytes([B[k]^4])+B[k+1:],i))
            if i.imm_size: k=i.imm_offset; J.append(('constant',a,B[:k]+bytes([B[k]^4])+B[k+1:],i))
        J.append(('blank',a,b'\x90'*z,i))
    return J
def main(home,hl,name,T,objs,ret=False,extra={}):
    M=maps(); M.update(extra); M.pop(name,None); r0=[]
    blkhome(home,hl); blk.clear(); R=[run(home,t,ret) for t in T]; bad=[r for r in R if len(r)!=6]; assert not bad,(len(bad),bad[:2])
    hc=bytes(u.mem_read(home,hl)); L=leaders(hc); print('retail %08x: %d runs, all end; blocks run %d of %d; calls %s'%(home,len(T),len({x for x in L if home+x in blk}),len(L),collections.Counter(x[0] for r in R for x in r[3]).most_common()),flush=True)
    miss=[x for x in L if home+x not in blk]; print('   not run in retail:',[hex(x) for x in sorted(miss)]) if miss else 0
    for p in objs:
        o=Obj(p); e,n,own,far=link(o,name,M); code=bytes(u.mem_read(e,n)); u.ctl_flush_tb(); blk.clear()
        d=[i for i,t in enumerate(T) if run(e,t,ret)!=R[i]]; L=leaders(code); ms=sorted(x for x in L if e+x not in blk)
        print('%s: %d bytes; differing runs %d of %d; blocks run %d of %d %s'%(p.split('/')[-1],n,len(d),len(T),len(L)-len(ms),len(L),[hex(x) for x in ms] or ''),flush=True)
        print('   own sections: %s; retail: %s'%([x[:46] for x in own],[x[:46] for x in far])); 
        if d: print('   first',T[d[0]]['what'],[x if not isinstance(x,bytes) else '..' for x in run(home,T[d[0]],ret)],[x if not isinstance(x,bytes) else '..' for x in run(e,T[d[0]],ret)]); continue
        sc,v=o.ext[name]; rel=[a-v for a,_,_ in o.rel(sc)]; J=places(code,rel); f=0; ms=[]; order=list(range(len(T))); random.Random(3).shuffle(order)
        for k,a,m,i in J:
            u.mem_write(e+a,m); u.ctl_flush_tb(); hit=False
            for q in order:
                if run(e,T[q],ret)!=R[q]: hit=True; order.remove(q); order.insert(0,q); break
            u.mem_write(e+a,code[a:a+len(m)]); u.ctl_flush_tb(); f+=hit
            if not hit: ms.append((k,hex(a),i.mnemonic+' '+i.op_str))
        print('   control: found %d of %d'%(f,len(J)),collections.Counter(j[0] for j in J)); [print('      not found',*x) for x in ms]
        assert all(run(e,T[q],ret)==R[q] for q in range(len(T)))
r=random.Random(11)
def animassign():
    """CAnimationEntry {BankIndex, AnimName, GroupName, Components}: Components 0, shared by both, or two objects {vtable, count}; count 1 releases; also x = x"""
    T=[]
    for k in range(400):
        m=[(A+0x3000,w32(X+0x140,DELR,X+0x180))]; O=[A+0x100+32*i for i in range(4)]
        for o in O: m.append((o,w32(A+0x3000,r.choice((1,1,2,5)),r.randrange(1<<31))))
        a=r.choice((0,)+tuple(O)); b=r.choice((0,a)+tuple(O)); t,x=A+0x40,A+0x600
        m.append((t,w32(*[r.randrange(1<<32) for _ in range(3)],a))); m.append((x,w32(*[r.randrange(1<<32) for _ in range(3)],b)))
        if k%20==0: x=t
        T.append(dict(what='this %x other %x self %d'%(a,b,x==t),mem=m,ecx=t,args=[x]))
    return T
main(0x471a09,0x46,'??4CAnimationEntry@@QAEAAV0@ABV0@@Z',animassign(),[p for p in ARG if p.endswith('.obj')],ret=True)
