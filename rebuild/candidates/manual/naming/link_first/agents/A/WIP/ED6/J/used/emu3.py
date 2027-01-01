"""emu3.py SCAN OBJDIR SIEVE OUT [k/n] : every different used copy of SIEVE against Fable.exe in the emulator (RS4's emu.py, deep: callees with an address run as Fable.exe's code on both sides, callees without one as the object's code), with
 - made-up memory that also holds the constants of both functions (type flags, sizes) and their neighbours, and seeds with lists, trees and vectors that are whole;
 - coverage: blocks of both functions, and of every callee that only one side calls;
 - planted mistakes: every jump turned, every constant and place changed, every call sent elsewhere, one at a time; those not noticed are listed.
 verdict: same+ = same, all blocks run, no mistake unnoticed; same? = same, with the holes named; differs; undecided"""
import sys,os,csv,hashlib; X=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used')
import emu2; from emu2 import *; import random; M_=M; cs=M.capstone; AR=M.ARE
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
    def run(s,*a): s.u.mem_write(0,Z64); return M.Emu.run(s,*a)          # low memory too: a number taken for a pointer writes there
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
    E.hints=sorted(hi)+[f32(x) for x in(1.0,-1.0,0.5,2.0,0.01)]; E.pair=(h,row,n); E.c3={}; E.k3=None
    kind=M.rkind(und.get(n,und.get(real,''))); dt=n[:3]=='??1' or n[:4] in('??_G','??_E'); e,end,unk=E.link(row,real); npop=M.pops(hb); cpop=M.pops(d)
    if npop is not None and cpop is not None and npop!=cpop: return 'differs','pops',0,'','',''
    npop=npop or cpop or 0; hr=(h,h+L); cr=(e,e+len(d)); base={}; HB=set(); CB=set(); dif=None; nd=0; dead=None; why=collections.Counter(); K_=None; E.watch(h,L); E.blocks(True); AB=set()
    for sd in SE:
        for k in((K_,) if K_ is not None else (0,4,8,12,16)):
            E.ab=set(); a=E.run(h,hr,npop,sd,k)
            if a[1] or not any(x[0]=='call' for x in a[2]): break
        if not a[1]: why[a[0].split()[0]]+=1; continue
        if any(x[0]=='call' for x in a[2]): K_=k
        AB|=E.ab; c=E.run(e,cr,npop,sd,k); q=one(a,c,kind,dt); HB|=a[7]; CB|=c[7]; base[sd]=(a,k)
        if q and q.startswith('dead'): dead=dead or q; q=None
        if q: nd+=1; dif=dif or 'seed %d: '%sd+q
    E.blocks(False); hl=M.leaders(hb,L); cl=M.leaders(d,len(d)); cov='%d/%d %d/%d'%(len(HB&hl),len(hl),len(CB&cl),len(cl))
    if not base: return 'undecided',str(dict(why)),0,cov,'',''
    if dif: return 'differs','%d of %d: %s'%(nd,len(base),dif),len(base),cov,'',''
    # callees of one side only
    ct=collections.Counter(min(T[ah(y[0])]) for p,y,t in R if t==20 and T.get(ah(y[0]))); ht=collections.Counter('%08x'%i.operands[0].imm for i in hc if i.operands and i.operands[0].type==x86.X86_OP_IMM and (i.group(cs.CS_GRP_CALL) or i.mnemonic=='jmp' and not h<=i.operands[0].imm<h+L)); hole=[]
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
    for i,p,nb,w in mu:
        E.u.mem_write(e+p,nb); E.u.ctl_flush_tb(); hit=False
        for sd in order:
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
