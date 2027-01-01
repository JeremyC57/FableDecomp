"""emu4.py SCAN OBJDIR SIEVE OUT [k/n] : emu3 with a second phase led by coverage (words that a run reads are changed; inputs that reach new code are kept; new / malloc may fail); every different used copy of SIEVE against Fable.exe in the emulator (RS4's emu.py, deep: callees with an address run as Fable.exe's code on both sides, callees without one as the object's code), with
 - made-up memory that also holds the constants of both functions (type flags, sizes) and their neighbours, and seeds with lists, trees and vectors that are whole;
 - coverage: blocks of both functions, and of every callee that only one side calls;
 - planted mistakes: every jump turned, every constant and place changed, every call sent elsewhere, one at a time; those not noticed are listed.
 verdict: same+ = same, all blocks run, no mistake unnoticed; same? = same, with the holes named; differs; undecided"""
import sys,os,csv,hashlib; X=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used')
import emu2; from emu2 import *; import random,time; LIM=float(os.environ.get('LIM','25')); LIMN=int(os.environ.get('LIMN','4000')); M_=M; cs=M.capstone; AR=M.ARE
K.D=X[1]+'/'; und={}
Z64=b'\0'*0x10000
class E3(M.Emu):
    def fill(s,seed):
        if getattr(s,'k3',None)==(s.pair,seed): return
        c=s.c3.get(seed)
        if c is None:
            if seed>=200: c=s.whole(seed)
            else:
                s.seed=None; M.Emu.fill(s,seed%90); r=random.Random(seed*7+1); a=bytearray(s.arena)
                if s.hints and seed>=0:
                    for i in random.Random(seed).sample(range(M.ASZ//4),M.ASZ//4//(5 if seed%2 else 12)): struct.pack_into('<I',a,4*i,r.choice(s.hints))
                    args=[r.choice(s.hints) if x<0x10000 and r.random()<.4 else x for x in s.args]
                else: args=s.args
                c=(bytes(a),s.heap0,args,s.this)
            s.c3[seed]=c
        s.arena,s.heap0,s.args,s.this=c; s.seed=seed; s.k3=(s.pair,seed); s.u.mem_write(AR,s.arena)
    def whole(s,seed):
        """memory in which every pointer field leads to something whole: a list head or tree header (circular), a vector (begin,end,end of storage) or an object again"""
        r=random.Random(seed); a=bytearray(M.ASZ); top=[0x100]; sm=[0,0,1,2,3,5,0xffffffff]+s.hints*2
        def alloc(n,al=16): p=(top[0]+al-1)//al*al; top[0]=p+n; return p if top[0]<M.ASZ-0x1000 else 0x80
        def w(o,v): struct.pack_into('<I',a,o,v&0xffffffff)
        el=r.choice((4,4,8,12,16,20,24,28,36,48,68,112)); shape=r.choice(('list','tree','vec','vec','obj','mix','mix')); hd=r.choice((4,8,16))
        def obj(d,size=0x140):
            o=alloc(size); i=0
            while i<size-12:
                k=shape if shape!='mix' else r.choice(('list','tree','vec','obj','val','val')); k=k if r.random()<.8 else 'val'
                if d<=0 or k=='val': w(o+i,r.choice(sm)); i+=4
                elif k=='list': w(o+i,AR+lst(d-1)); i+=4
                elif k=='tree': t,n=tree(d-1); w(o+i,AR+t); w(o+i+4,n); i+=8
                elif k=='vec': b,n,c=vec(d-1); w(o+i,AR+b if c else 0); w(o+i+4,AR+b+n if c else 0); w(o+i+8,AR+b+c if c else 0); i+=12
                else: w(o+i,AR+obj(d-1,0x40)); i+=4
            return o
        def val(d): return r.choice(sm) if d<=0 or r.random()<.6 else AR+obj(d-1,0x40)
        def lst(d):
            N=[alloc(16+el) for _ in range(1+r.choice((0,0,1,2,3)))]
            for i,x in enumerate(N):
                w(x,AR+N[(i+1)%len(N)]); w(x+4,AR+N[i-1])
                for q in range(8,16+el-3,4): w(x+q,val(d))
            return N[0]
        def tree(d):
            n=r.choice((0,0,1,2,3,5,7)); h=alloc(20+el+8); N=[alloc(20+el+8) for _ in range(n)]
            keys=sorted(r.choice(sm+[10,20,30,40]) for _ in range(n)); keys=sorted(keys,key=lambda v:v if v<1<<31 else v-(1<<32))
            def b(lo,hi,par):
                if lo>=hi: return 0
                m=(lo+hi)//2; x=N[m]; w(x,1); w(x+4,AR+par); w(x+8,b(lo,m,x)); w(x+12,b(m+1,hi,x)); w(x+16,keys[m])
                for q in range(20,20+el,4): w(x+q,val(d))
                return AR+x
            w(h,0); w(h+4,b(0,n,h)); w(h+8,AR+(N[0] if n else h)); w(h+12,AR+(N[-1] if n else h)); return h,n
        def vec(d):
            n=r.choice((0,1,1,2,3,4)); c=n+r.choice((0,0,1,4)); b=alloc(el*max(c,1)+8)
            for q in range(0,el*c,4): w(b+q,val(d))
            return b,n*el,c*el
        this=obj(3); al=r.choice((0,1,2,3))
        b,n,c=vec(1); iters=[AR+b,AR+b+n,AR+b+n]
        def arg(i): return r.choice((AR+obj(2,0x60),AR+obj(1,0x60),r.choice(sm),r.choice((0,1,2,3))))
        args=[arg(i) for i in range(12)]; t=AR+this
        if al==1:                                         # a range inside the vector that `this` is
            b2,n2,c2=vec(1); w(this,AR+b2); w(this+4,AR+b2+n2); w(this+8,AR+b2+c2); k=el*r.randrange(n2//el+1); k2=el*r.randrange(k//el,n2//el+1); args[0]=AR+b2+k; args[1]=r.choice((AR+b2+k2,args[1],args[1]))
        elif al==2: args[0:3]=iters[:2]+[AR+alloc(0x400)]; t=AR+b; args[8]=AR+b+n
        elif al==3:                                       # an iterator of the list or tree at `this`
            f=struct.unpack_from('<I',a,this)[0]-AR
            if 0<f<M.ASZ-16: args[0]=r.choice((AR+f,struct.unpack_from('<I',a,f)[0] or AR+f,struct.unpack_from('<I',a,f+8)[0] or AR+f)); args[r.choice((1,2))]=args[0]
        if r.random()<.5: w(args[0]-AR,r.choice((AR+lst(1),struct.unpack_from('<I',a,args[0]-AR)[0]))) if AR<=args[0]<AR+M.ASZ-16 else None
        h=bytes(r.getrandbits(8) for _ in range(0x1000)); return bytes(a),h,args,t
    def run(s,entry,rng,npop,seed,k):
        s.u.mem_write(0,Z64); s.fail=s.fl.get(seed,0); s.rd_=[]; u=s.u; s.fill(seed); s.w={}; s.blk=set(); s.rng=rng; heap=M.HEAP; nn=0; ev=[]; esp=M.STK+0x30000
        u.mem_write(0,b'\0'*0x1000); u.mem_write(M.STK+0x2e000,b'\0'*0x2400)
        u.mem_write(esp,struct.pack('<I12I',M.SENT,*s.args))
        for r,v in((M.UC_X86_REG_ESP,esp),(M.UC_X86_REG_ECX,s.this),(M.UC_X86_REG_EDX,s.args[8]),(M.UC_X86_REG_EAX,0),(M.UC_X86_REG_EBX,0x11),(M.UC_X86_REG_ESI,0x12),(M.UC_X86_REG_EDI,0x13),(M.UC_X86_REG_EBP,0x14),(M.UC_X86_REG_EFLAGS,2)): u.reg_write(r,v)
        ip=entry; st='limit'; left=15000
        for _ in range(40):
            try: u.emu_start(ip,M.SENT,timeout=0,count=left if _<3 else 3000)
            except M.UcError as e: err=e.errno
            else: err=0
            ip=u.reg_read(M.UC_X86_REG_EIP); sp=u.reg_read(M.UC_X86_REG_ESP)
            if ip==M.SENT: st='ok'; break
            if err==0 and ip not in s.new and ip not in s.dele: st='limit'; break
            if err not in(0,M.UC_ERR_FETCH_PROT,M.UC_ERR_FETCH_UNMAPPED): st='fault %x e%d'%(ip,err); break
            try: ret,a0,a1=struct.unpack('<III',u.mem_read(sp,12))
            except M.UcError: st='fault'; break
            if ip in s.dele: ev.append((s.dele[ip],a0)); pop=0; eax=0
            elif ip in s.new: ev.append((s.new[ip],a0)); nn+=1; pop=0; eax=0 if s.fail==nn else heap; u.mem_write(heap,s.heap0); heap+=0x1000
            else:
                if len(ev)>30: st='limit'; break
                try: args=struct.unpack('<%dI'%(k//4),u.mem_read(sp+4,k)) if k else ()
                except M.UcError: st='fault'; break
                ev.append(('call',ip,u.reg_read(M.UC_X86_REG_ECX))+args); pop=k; eax=s.args[len(ev)%12]
            u.reg_write(M.UC_X86_REG_ESP,sp+4+pop); u.reg_write(M.UC_X86_REG_EAX,eax); ip=ret
            u.reg_write(M.UC_X86_REG_ECX,0x77); u.reg_write(M.UC_X86_REG_EDX,0x78)
            if ip==M.SENT: st='ok'; break
        esp2=u.reg_read(M.UC_X86_REG_ESP); clean=st=='ok' and esp2==esp+4+npop and u.reg_read(M.UC_X86_REG_EBX)==0x11 and u.reg_read(M.UC_X86_REG_ESI)==0x12 and u.reg_read(M.UC_X86_REG_EDI)==0x13
        fin={a:bytes(u.mem_read(a,4)) for a in s.w}
        out=(st,clean,ev,{a:v for a,v in fin.items() if v!=s.w[a]},u.reg_read(M.UC_X86_REG_EAX),u.reg_read(M.UC_X86_REG_EDX),u.reg_read(M.UC_X86_REG_ST0) if st=='ok' else 0,s.blk)
        for a,v in s.w.items(): u.mem_write(a,v)
        if heap!=M.HEAP or any(M.HEAP<=a<M.HEAP+0x100000 for a in s.w): u.mem_write(M.HEAP,b'\0'*max(0x1000,min(heap-M.HEAP,0x40000)))
        return out
    fl={}; rh=None
    def reads(s,on):
        if s.rh: s.u.hook_del(s.rh); s.rh=None
        if on: s.rh=s.u.hook_add(M.UC_HOOK_MEM_READ,lambda u,t,a,z,v,_: s.rd_.append((a,z)) if len(s.rd_)<3000 else None,begin=AR,end=AR+M.ASZ-1); s.u.ctl_flush_tb()
    def blocks(s,on):
        if getattr(s,'bh',None): s.u.hook_del(s.bh); s.bh=None
        if on: s.ab=set(); s.bh=s.u.hook_add(M.UC_HOOK_BLOCK,lambda u,a,z,_: s.ab.add(a),begin=M.IB,end=M.IB+s.isz-1); s.u.ctl_flush_tb()
E=E3(); E.defs={}; E.c3={}; E.pair=None; E.hints=[]
f32=lambda x: struct.unpack('<I',struct.pack('<f',x))[0]
SE=list(range(0,40))+list(range(60,90))+list(range(200,420))
def one(h,c,kind,dt):
    """difference of two runs, None = none"""
    if not c[1]: return 'copy ends: '+c[0]
    if len(h[2])!=len(c[2]) or not all(len(p)==len(q) and p[0]==q[0] and all(E.same(x,y) for x,y in zip(p[1:],q[1:])) for p,q in zip(h[2],c[2])):
        g=lambda l,i:' '.join(x if isinstance(x,str) else hex(x) for x in l[i]) if i<len(l) else 'nothing'; i=next((i for i,(p,q) in enumerate(zip(h[2],c[2])) if not(p[0]==q[0] and len(p)==len(q) and all(E.same(x,y) for x,y in zip(p[1:],q[1:])))),min(len(h[2]),len(c[2])))
        if i<min(len(h[2]),len(c[2])) and h[2][i][0]=='call' and h[2][i][:2]==c[2][i][:2] and h[2][i][3:]==c[2][i][3:] and 0x77 in(h[2][i][2],c[2][i][2]) and len(h[2])==len(c[2]): pass
        else: return 'calls: Fable.exe %s, copy %s'%(g(h[2],i),g(c[2],i))
    for a in sorted(set(h[3])|set(c[3])):
        g=lambda m: struct.unpack('<I',m[a])[0] if a in m else None
        x,y=g(h[3]),g(c[3])
        if x is None or y is None:
            if AR<=a<AR+M.ASZ: o=struct.unpack_from('<I',E.arena,a-AR)[0]
            elif M.HEAP<=a: o=struct.unpack_from('<I',E.heap0,(a-M.HEAP)%0x1000)[0]
            elif M.IB<=a<M.IB+E.isz-4: o=struct.unpack_from('<I',E.im,a-M.IB)[0]
            else: continue
            x=o if x is None else x; y=o if y is None else y
        if not E.same(x,y):
            if dt and E.this<=a<E.this+0x400: return 'dead this+%x: Fable.exe %x, copy %x'%(a-E.this,x,y)
            return 'memory %s: Fable.exe %x, copy %x'%('this+%x'%(a-E.this) if E.this<=a<E.this+0x400 else hex(a),x,y)
    if kind=='bool' and bool(h[4]&255)!=bool(c[4]&255): return 'returns %x, copy %x'%(h[4]&255,c[4]&255)
    if kind=='eax' and not E.same(h[4],c[4]): return 'returns %x, copy %x'%(h[4],c[4])
    if kind=='st' and h[6]!=c[6]: return 'returns another float'
SEV=[0,0,1,2,3,0xffffffff,4,8]
def lead(h,hr,e,cr,npop,kind,dt,base,HB,CB,AB,hl,cl,K_,oneside):
    rnd=random.Random(h); n=0; nid=1000; sd_=[]; t0=time.time(); k=K_ if K_ is not None else 0; ks=(0,4,8,12,16) if K_ is None else (K_,); E.fl={}
    side=set()
    for za in oneside: l2,_=flen(za); side|={za+q for q in M.leaders(rd(za,l2),l2)}
    full=lambda: not(hl-HB) and not(cl-CB) and not(side-AB)
    E.reads(True); RD={}
    def go(sid):
        for k_ in ks:
            E.ab=set(); a=E.run(h,hr,npop,sid,k_)
            if a[1] or not any(x[0]=='call' for x in a[2]): break
        RD[sid]=list(dict.fromkeys(E.rd_))[:400]
        if not a[1]: return None
        c=E.run(e,cr,npop,sid,k_); ab=set(E.ab); q=one(a,c,kind,dt)
        for x in dict.fromkeys(E.rd_):
            if x not in RD[sid] and len(RD[sid])<500: RD[sid].append(x)
        return a,c,q,k_,ab
    pool=sorted(base,key=lambda s_:-len(base[s_][0][7]))[:25]
    for s_ in pool: go(s_)
    new=len(pool); kept=0
    while time.time()-t0<LIM and n<LIMN:
        if full() and n>250: break
        n+=1; s_=pool[-1-min(int(rnd.expovariate(.25)),len(pool)-1)] if rnd.random()<.6 else rnd.choice(pool)
        ar,hp,args,th=E.c3[s_]; a=bytearray(ar); args=list(args); rds=RD.get(s_) or [(th,4)]; fl=0
        for _ in range(rnd.choice((1,1,1,2,2,3,5))):
            m=rnd.random()
            val=lambda cur: (lambda w: w if w is not None else 0)(rnd.choice((rnd.choice(SEV),rnd.choice(SEV),rnd.choice(E.hints or SEV),cur^(1<<rnd.randrange(32)),cur^(1<<rnd.randrange(8)),cur+rnd.choice((1,-1,4,-4,8,12)),struct.unpack_from('<I',a,(rnd.choice(rds)[0]-AR)&~3)[0],struct.unpack_from('<I',a,(rnd.choice(rds)[0]-AR)&~3)[0],rnd.choice(args),AR+0x400+4*rnd.randrange(0x3000),rnd.choice(rds)[0]&~3)))&0xffffffff
            if m<.12: i=rnd.randrange(6); args[i]=val(args[i])
            elif m<.16: args[8]=val(args[8])
            elif m<.2: fl=rnd.choice((1,1,2,3))
            elif m<.24: th=rnd.choice((th,args[0] if AR<=args[0]<AR+M.ASZ-0x1000 else th))
            else:
                x,z=rnd.choice(rds); x-=AR
                if x<0 or x+4>M.ASZ: continue
                if z==1: a[x]=rnd.choice((0,1,a[x]^(1<<rnd.randrange(8)),255,rnd.choice(E.hints or SEV)&255))
                else: x&=~3; struct.pack_into('<I',a,x,val(struct.unpack_from('<I',a,x)[0]))
        nid+=1; E.c3[nid]=(bytes(a),hp,args,th); 
        if fl: E.fl[nid]=fl
        g=go(nid)
        if g is None: E.c3.pop(nid); RD.pop(nid,0); continue
        a_,c_,q,k_,ab=g
        if q and not q.startswith('dead'): E.reads(False); return 'led %d: '%n+q,n
        nw=(a_[7]&hl)-HB or (c_[7]&cl)-CB or (ab&side)-AB; HB|=a_[7]; CB|=c_[7]; AB|=ab
        if nw: pool.append(nid); base[nid]=(a_,k_); E.cbk[nid]=c_[7]; kept+=1
        elif rnd.random()<.12 and len(base)<420: E.cbk[nid]=c_[7]; base[nid]=(a_,k_); pool.append(nid) if rnd.random()<.3 else 0
        else: E.c3.pop(nid); RD.pop(nid,0)
    E.reads(False); return None,n
def judge(h,row,n,only):
    o=Ob(X[1]+'/%s.obj'%row); d,R,sc,v=o.code(n); real=next(x for x in E.ob(row).ext if ah(x.decode('latin1'))==n).decode('latin1'); L,seen=flen(h); hb=rd(h,L)
    hc=[seen[p] for p in sorted(seen)]; rel={p for p,_,_ in R}; ci=list(M.MD.disasm(d,0)); hi=set()
    for side,I in((0,hc),(1,ci)):
        for i in I:
            if side and any(p in rel for p in range(i.address,i.address+i.size)): continue
            for q in i.operands:
                v_=q.imm&0xffffffff if q.type==x86.X86_OP_IMM else None
                if v_ and v_>1 and not i.group(cs.CS_GRP_JUMP) and not i.group(cs.CS_GRP_CALL) and not 0x401000<=v_<0x1c00000: hi.add(v_)
    for v_ in list(hi):
        if v_<0x10000: hi|={v_+1,v_-1,v_|0x1000}|{v_&~(1<<b) for b in range(16) if v_>>b&1}
    E.fl={}; E.hints=sorted(hi)+[f32(x) for x in(1.0,-1.0,0.5,2.0,0.01)]; E.pair=(h,row,n); E.c3={}; E.k3=None
    kind=M.rkind(und.get(n,und.get(real,''))); dt=n[:3]=='??1' or n[:4] in('??_G','??_E'); e,end,unk=E.link(row,real); npop=M.pops(hb); cpop=M.pops(d)
    if npop is not None and cpop is not None and npop!=cpop: return 'differs','pops',0,'','',''
    npop=npop or cpop or 0; hr=(h,h+L); cr=(e,e+len(d)); base={}; E.cbk={}; HB=set(); CB=set(); dif=None; nd=0; dead=None; why=collections.Counter(); K_=None; E.watch(h,L); E.blocks(True); AB=set()
    for sd in SE:
        for k in((K_,) if K_ is not None else (0,4,8,12,16)):
            E.ab=set(); a=E.run(h,hr,npop,sd,k)
            if a[1] or not any(x[0]=='call' for x in a[2]): break
        if not a[1]: why[a[0].split()[0]]+=1; continue
        if any(x[0]=='call' for x in a[2]): K_=k
        c=E.run(e,cr,npop,sd,k); AB|=E.ab; q=one(a,c,kind,dt); HB|=a[7]; CB|=c[7]; base[sd]=(a,k); E.cbk[sd]=c[7]
        if q and q.startswith('dead'): dead=dead or q; q=None
        if q: nd+=1; dif=dif or 'seed %d: '%sd+q
    hl=M.leaders(hb,L); cl=M.leaders(d,len(d))
    ct=collections.Counter(min(T[ah(y[0])]) for p,y,t in R if t==20 and T.get(ah(y[0]))); ht=collections.Counter('%08x'%i.operands[0].imm for i in hc if i.operands and i.operands[0].type==x86.X86_OP_IMM and (i.group(cs.CS_GRP_CALL) or i.mnemonic=='jmp' and not h<=i.operands[0].imm<h+L))
    OS_=[int(z,16) for z in set(ct)^set(ht) if int(z,16) not in E.new and int(z,16) not in E.dele and not 0xbfe000<int(z,16)<0xc10000]
    if base and not dif: dif,nf=lead(h,hr,e,cr,npop,kind,dt,base,HB,CB,AB,hl,cl,K_,OS_); nd+=dif is not None
    E.blocks(False); hl=M.leaders(hb,L); cl=M.leaders(d,len(d)); cov='%d/%d %d/%d'%(len(HB&hl),len(hl),len(CB&cl),len(cl))
    if not base: return 'undecided',str(dict(why)),0,cov,'',''
    if dif: return 'differs','%d of %d: %s'%(nd,len(base),dif),len(base),cov,'',''
    # callees of one side only
    hole=[]
    for z in set(ct)^set(ht):
        za=int(z,16)
        if za in E.new or za in E.dele or za>0xbfe000 and za<0xc10000: continue
        l2,s2=flen(za); ld={za+q for q in M.leaders(rd(za,l2),l2)}; miss=len(ld-AB); 
        if miss: hole.append('%s %d of %d blocks not run'%(z,miss,len(ld)))
    if len(HB&hl)<len(hl): hole.append('Fable.exe blocks not run: '+' '.join('%x'%x for x in sorted(hl-HB)))
    if len(CB&cl)<len(cl): hole.append('copy blocks not run: '+' '.join('%x'%x for x in sorted(cl-CB)))
    # planted mistakes
    mu=[]; 
    for i in ci:
        if i.address not in range(len(d)): continue
        b=d[i.address:i.address+i.size]; rl=[p for p in rel if i.address<=p<i.address+i.size]
        if i.bytes[0]&0xf0==0x70: mu.append((i,i.address,bytes([b[0]^1]),'jump turned'))
        elif i.bytes[0]==0x0f and i.bytes[1]&0xf0==0x80: mu.append((i,i.address+1,bytes([b[1]^1]),'jump turned'))
        elif i.mnemonic=='call' and rl: mu.append((i,rl[0],struct.pack('<I',(0x401400-(e+rl[0]+4))&0xffffffff),'call elsewhere'))
        elif i.disp_offset and not any(p==i.address+i.disp_offset for p in rl) and any(q.type==x86.X86_OP_MEM and q.mem.base not in(x86.X86_REG_ESP,x86.X86_REG_EBP) for q in i.operands) and i.mnemonic not in('nop','lea') : mu.append((i,i.address+i.disp_offset,bytes([b[i.disp_offset]^4]),'place +4'))
        elif i.imm_offset and not any(p==i.address+i.imm_offset for p in rl) and not i.group(cs.CS_GRP_JUMP) and i.mnemonic!='ret' and not(i.operands[0].type==x86.X86_OP_REG and i.operands[0].reg==x86.X86_REG_ESP): mu.append((i,i.address+i.imm_offset,bytes([b[i.imm_offset]^1]),'constant')) 
    order=sorted(base,key=lambda s_:-len(base[s_][0][7])); sur=[]
    cls=sorted(cl)
    for i,p,nb,w in mu:
        lb=max(x for x in cls if x<=i.address); od=[x for x in order if lb in E.cbk.get(x,())][:90]
        E.u.mem_write(e+p,nb); E.u.ctl_flush_tb(); hit=False
        for sd in od:
            a,k=base[sd]; E.fill(sd); c=E.run(e,cr,npop,sd,k); q=one(a,c,kind,False)
            if q: hit=True; break
        E.u.mem_write(e+p,bytes(E.u.mem_read(e+p,0))+d[p:p+len(nb)] if w!='call elsewhere' else struct.pack('<I',0)); 
        if w=='call elsewhere': e2,_,_=E.link(row,real); assert e2==e
        E.u.ctl_flush_tb()
        if not hit: sur.append('%x %s %s [%s]'%(i.address,i.mnemonic,i.op_str,w))
    return ('same+' if not hole and not sur and not dead else 'same?'),(dead or ''),len(base),cov,'; '.join(hole),'%d of %d: '%(len(sur),len(mu))+'; '.join(sur)
if __name__=='__main__':
    R=list(csv.DictReader(open(X[2],encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); G=collections.OrderedDict()
    for r in R: G.setdefault((r['home'],r['group']),r)
    L_=list(G.values()); k,n_=map(int,(X[4] if len(X)>4 else '0/1').split('/')); L_=L_[k::n_]; FN=sorted({r['function'] for r in L_}); done=set(); old=[]
    if os.path.exists(X[3]): old=[l for l in open(X[3],encoding='latin1') if l.endswith('\n')]; done={tuple(l.split('\t')[:3:2]) for l in old}
    SCN={(r['home'],r['row']):r['function_RS4'] for r in csv.DictReader(open(X[0],encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)}
    for blk in M.subprocess.run(['llvm-undname'],input='\n'.join(sorted({SCN[r['home'],r['row']] for r in L_}))+'\n',capture_output=True,text=True).stdout.split('\n\n'):
        w=blk.strip().split('\n')
        if len(w)>1: und[ah(w[0])]=w[1]
    out=open(X[3],'a',encoding='latin1',errors='replace'); c=collections.Counter()
    for r in L_:
        if (r['home'],r['group']) in done: continue
        n=ah(SCN[r['home'],r['row']])
        try: q=judge(int(r['home'],16),r['row'],n,None)
        except Exception as x: q=('error',repr(x)[:150],0,'','','')
        c[q[0]]+=1; out.write('\t'.join([r['home'],r['row'],r['group'],q[0],str(q[2]),q[3],q[1][:300],q[4][:400],q[5][:900],r['finding'][:400],n[:160]]).replace('\n',' ')+'\n'); out.flush()
    print(c)
