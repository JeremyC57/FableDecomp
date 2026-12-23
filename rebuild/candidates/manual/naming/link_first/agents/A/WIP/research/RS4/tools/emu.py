"""emu.py [--test] [--only substring]: does a differing copy DO the same as the landed row?
Runs retail's function at its place in Fable.exe and the copy's code (linked by name to retail's addresses) in an emulator on the same made-up memory,
SEEDS times, and compares the calls that leave the code (operator new/delete, virtual and other indirect calls, imports), what is written to memory, and the
return value. work/emu.tsv: function, shape, copies, verdict (same / same_dead = differs only in what is left in the destroyed object / differs / undecided), runs used, blocks covered in both, first difference.
--test: deliberate mistakes in 150 copies (a changed branch, constant or callee); prints how many the emulator reports."""
import sys,os; S=os.environ['S']; H=S+'/research/RS4/'; sys.path[:0]=[H+'work/py',H+'tools']
import pickle,struct,collections as C,random,re,subprocess,hashlib
from unicorn import *; from unicorn.x86_const import *
import capstone; import copies2 as K
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
EXE=S+'/dl/game/Fable The Lost Chapters/Fable.exe'; IB=0x400000
CODE,STK,ARE,HEAP=0x20000000,0x30000000,0x40000000,0x60000000; ASZ=0x40000; SENT=0x7fff0000
SEEDS=90
NEWN={'??2@YAPAXI@Z','_malloc','??_U@YAPAXI@Z'}; DELN={'??3@YAXPAX@Z','_free','??_V@YAXPAX@Z'}
def names():
    A=C.defaultdict(C.Counter); self_={}
    for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
        a,n=l.rstrip('\n').split('\t')[:2]; self_.setdefault(n,set()).add(int(a,16))
    for i,l in enumerate(open(S+'/lanes/LK2/out4/uses_all.tsv',errors='replace')):
        w=l.rstrip('\n').split('\t')
        if i and w[3]=='row':
            try: A[w[0]][int(w[6],16)]+=1
            except ValueError: pass
    T={}
    for f in('link','link_reach'):
        for l in open(S+'/lanes/LK2/out4/%s/tables.tsv'%f):
            w=l.split('\t')
            if re.fullmatch('[0-9a-f]{8}',w[2]): T[w[0]]=int(w[2],16)
    N={n:c.most_common(1)[0][0] for n,c in A.items() if len(c)==1}
    N.update({n:min(a) for n,a in self_.items() if len(a)==1}); N.update(T); return N
class Emu:
    def __init__(s):
        s.N=names(); s.new={s.N[n]:n for n in NEWN if n in s.N}; s.dele={s.N[n]:n for n in DELN if n in s.N}; b=open(EXE,'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
        isz=(struct.unpack_from('<I',b,pe+24+56)[0]+0xfff)&~0xfff; s.isz=isz
        im=bytearray(isz)
        for i in range(ns):
            vs,va,rs,rp=struct.unpack_from('<IIII',b,so+40*i+8); d=b[rp:rp+min(rs,vs or rs)]; im[va:va+len(d)]=d
        s.im=bytes(im[:isz]); u=s.u=Uc(UC_ARCH_X86,UC_MODE_32)
        u.mem_map(0,0x10000,UC_PROT_READ|UC_PROT_WRITE); u.mem_map(IB,isz); u.mem_write(IB,s.im)
        u.mem_map(CODE,0x100000); u.mem_map(STK,0x40000,UC_PROT_READ|UC_PROT_WRITE)
        u.mem_map(ARE,ASZ,UC_PROT_READ|UC_PROT_WRITE); u.mem_map(HEAP,0x100000,UC_PROT_READ|UC_PROT_WRITE)
        s.w={}; s.blk=set(); s.rng=(0,0); s.hh=None
        for a,z in((IB,isz),(CODE,0x100000),(ARE,ASZ),(HEAP,0x100000)): u.hook_add(UC_HOOK_MEM_WRITE,s.wr,begin=a,end=a+z-1)
        u.hook_add(UC_HOOK_BLOCK,s.bl,begin=CODE,end=CODE+0xfffff)
        for a in list(s.new)+list(s.dele): u.hook_add(UC_HOOK_BLOCK,s.stop,begin=a,end=a)
        s.obs={}; s.seed=None; s.defs=pickle.load(open(H+'work/defs.pkl','rb')); s.fc={}
    def bl(s,u,a,z,_):
        if s.rng[0]<=a<s.rng[1]: s.blk.add(a-s.rng[0])
    def stop(s,u,a,z,_): u.emu_stop()
    def watch(s,a,n):
        if s.hh: s.u.hook_del(s.hh)
        s.hh=s.u.hook_add(UC_HOOK_BLOCK,s.bl,begin=a,end=a+n-1)
    def wr(s,u,t,a,z,v,_):
        if STK<=a<STK+0x40000 or a<0x10000: return
        for x in range(a&~3,a+z,4):
            if x not in s.w: s.w[x]=bytes(u.mem_read(x,4))
    def fill(s,seed):
        if s.seed==seed: return
        if seed in s.fc: s.arena,s.heap0,s.args,s.this=s.fc[seed]; s.seed=seed; s.u.mem_write(ARE,s.arena); return
        r=random.Random(seed); s.seed=seed; pn,ps=[(.25,.25),(.1,.5),(.45,.2),(.05,.1),(.15,.35)][seed%5] if seed<60 else (.88,.06); o=bytearray()
        for i in range(ASZ//4):
            x=r.random(); o+=struct.pack('<I',0 if x<pn else r.choice((1,1,1,2,3,5,16,0x100,0x01010101,r.getrandbits(8),r.getrandbits(32))) if x<pn+ps else ARE+0x400+r.randrange((ASZ-0x4000)//4)*4)
        if 40<=seed<60:                                  # vectors: begin, end, end of storage; element numbers and sizes stay small
            q=bytearray(o)
            for i in range(0,ASZ//4-2,3):
                if r.random()<.7:
                    b=ARE+0x4000+r.randrange(0x8000)*4; n=r.choice((0,1,2,3))*r.choice((4,8,12,16,24,48)); struct.pack_into('<III',q,4*i,b,b+n,b+n+r.choice((0,0,48,96)))
            o=q
        s.arena=bytes(o); s.u.mem_write(ARE,s.arena)
        s.heap0=bytes(r.getrandbits(8) for _ in range(0x1000))
        s.args=[r.choice((0,1,1,2,3,7,ARE+0x1000+r.randrange(0x4000)*4,ARE+0x1000+r.randrange(0x4000)*4,ARE+0x1000+r.randrange(0x4000)*4)) for _ in range(12)]
        s.this=ARE+0x2000+r.randrange(0x1000)*(12 if seed>=40 else 4)//(3 if seed>=40 else 1)
        if 40<=seed<60:
            s.this=ARE+(0x801+r.randrange(0x500))*12; b=ARE+0x20000+r.randrange(0x800)*4; n=r.choice((1,2,3))*r.choice((4,8,12,16,24,48)); s.args[0:3]=[b,b+n,b+0x8000]
            if seed%3==0: s.args[0:3]=[ARE+0x3000+12*r.randrange(0x400),r.choice((1,2,3)),ARE+0x3000+12*r.randrange(0x400)]
            s.args[8]=r.choice((b+n,s.args[1]))
        if seed>=60:                                     # nearly empty objects; 60-79: arrays of 240 bytes (a whole number of elements of nearly every size)
            s.this=ARE+0x2000+r.randrange(0x1000)*4; b=ARE+0x20000+r.randrange(0x800)*4; x=ARE+0x1000+r.randrange(0x200)*4
            if seed<80:
                q=bytearray(s.arena); L_=240*r.choice((1,1,2)); j=r.choice((0,0,240,L_)); struct.pack_into('<III',q,s.this-ARE,b,b+L_,b+L_+r.choice((0,0,480))); s.arena=bytes(q); s.u.mem_write(ARE,s.arena)
                if seed%2: s.args[0:5]=[b+j,x,x+64,r.choice((1,1,2)),r.choice((0,1))]
                else: s.args[0:3]=[b+0x4000,x,x+64]; s.args[8]=b+L_; s.this=b
            else: s.args[0:3]=[r.choice((0,1,x)),x,x+64]
        s.fc[seed]=(s.arena,s.heap0,s.args,s.this)
    def run(s,entry,rng,npop,seed,k):
        u=s.u; s.fill(seed); s.w={}; s.blk=set(); s.rng=rng; heap=HEAP; ev=[]; esp=STK+0x30000
        u.mem_write(0,b'\0'*0x1000); u.mem_write(STK+0x2e000,b'\0'*0x2400)
        u.mem_write(esp,struct.pack('<I12I',SENT,*s.args))
        for r,v in((UC_X86_REG_ESP,esp),(UC_X86_REG_ECX,s.this),(UC_X86_REG_EDX,s.args[8]),(UC_X86_REG_EAX,0),(UC_X86_REG_EBX,0x11),(UC_X86_REG_ESI,0x12),(UC_X86_REG_EDI,0x13),(UC_X86_REG_EBP,0x14),(UC_X86_REG_EFLAGS,2)): u.reg_write(r,v)
        ip=entry; st='limit'; left=15000
        for _ in range(40):
            try: u.emu_start(ip,SENT,timeout=0,count=left if _<3 else 3000)
            except UcError as e: err=e.errno
            else: err=0
            ip=u.reg_read(UC_X86_REG_EIP); sp=u.reg_read(UC_X86_REG_ESP)
            if ip==SENT: st='ok'; break
            if err==0 and ip not in s.new and ip not in s.dele: st='limit'; break
            if err not in(0,UC_ERR_FETCH_PROT,UC_ERR_FETCH_UNMAPPED): st='fault %x e%d'%(ip,err); break
            try: ret,a0,a1=struct.unpack('<III',u.mem_read(sp,12))
            except UcError: st='fault'; break
            if ip in s.dele: ev.append((s.dele[ip],a0)); pop=0; eax=0
            elif ip in s.new: ev.append((s.new[ip],a0)); eax=heap; pop=0; u.mem_write(heap,s.heap0); heap+=0x1000
            else:
                if len(ev)>30: st='limit'; break
                try: args=struct.unpack('<%dI'%(k//4),u.mem_read(sp+4,k)) if k else ()
                except UcError: st='fault'; break
                ev.append(('call',ip,u.reg_read(UC_X86_REG_ECX))+args); pop=k; eax=s.args[len(ev)%12]
            u.reg_write(UC_X86_REG_ESP,sp+4+pop); u.reg_write(UC_X86_REG_EAX,eax); ip=ret
            u.reg_write(UC_X86_REG_ECX,0x77); u.reg_write(UC_X86_REG_EDX,0x78)
            if ip==SENT: st='ok'; break
        esp2=u.reg_read(UC_X86_REG_ESP); clean=st=='ok' and esp2==esp+4+npop and u.reg_read(UC_X86_REG_EBX)==0x11 and u.reg_read(UC_X86_REG_ESI)==0x12 and u.reg_read(UC_X86_REG_EDI)==0x13
        fin={a:bytes(u.mem_read(a,4)) for a in s.w}
        out=(st,clean,ev,{a:v for a,v in fin.items() if v!=s.w[a]},u.reg_read(UC_X86_REG_EAX),u.reg_read(UC_X86_REG_EDX),u.reg_read(UC_X86_REG_ST0) if st=='ok' else 0,s.blk)
        for a,v in s.w.items(): u.mem_write(a,v)
        if heap!=HEAP or any(HEAP<=a<HEAP+0x100000 for a in s.w): u.mem_write(HEAP,b'\0'*max(0x1000,min(heap-HEAP,0x40000)))
        return out
    def ob(s,o):
        if o not in s.obs:
            if len(s.obs)>40: s.obs.clear()
            s.obs[o]=K.Ob(K.D+o+'.obj')
        return s.obs[o]
    def link(s,oname,name):
        """the copy's code at CODE; every name goes to retail's address, or to the object's own section when no address is known"""
        o0=s.ob(oname); place={}; at=[CODE]; unk=[]; s.back={}; todo=[]
        def put(o,sc):
            if (o,sc) in place: return place[(o,sc)]
            a=place[(o,sc)]=at[0]; d=bytearray(o.data(sc)); at[0]=(a+len(d)+31)&~15
            if at[0]>CODE+0xf0000: raise MemoryError
            todo.append((o,sc,a,d)); return a
        sc,v=o0.ext[name.encode('latin1')]; e=put(o0,sc)+v; end=e+o0.end(sc,v)-v
        while todo:
            o,q,a,d=todo.pop()
            for ra,si,ty in o.rel(q):
                m,tsc,tv,cl=o.N[si]; n=m.decode('latin1'); ad=struct.unpack_from('<I',d,ra)[0] if ra+4<=len(d) else 0
                if cl==2 and n in s.N and not(o is o0 and tsc>0 and tsc==sc): t=s.N[n]
                elif tsc>0: t=put(o,tsc)+tv; s.back[t+ad]=n
                elif n in s.defs: o2=s.ob(s.defs[n]); ts2,tv2=o2.ext[m]; t=put(o2,ts2)+tv2; s.back[t+ad]=n
                else: t=0x70000000+(int(hashlib.md5(m).hexdigest()[:5],16)<<4); unk.append(n)
                if ty==0x14: struct.pack_into('<I',d,ra,(t+ad-(a+ra+4))&0xffffffff)
                elif ty==6: struct.pack_into('<I',d,ra,(t+ad)&0xffffffff)
                elif ty==7: struct.pack_into('<I',d,ra,(t+ad-IB)&0xffffffff)
            s.u.mem_write(a,bytes(d))
        s.top=at[0]; s.u.ctl_flush_tb()
        return e,end,unk
    def same(s,x,y):
        """x: retail's word, y: the copy's; an address inside the copy's own data is the same when the data is the same"""
        if x==y or(STK<=x<STK+0x40000 and STK<=y<STK+0x40000): return True
        if CODE<=y<s.top and IB<=x<IB+s.isz:
            a=bytes(s.u.mem_read(y,24)); b=bytes(s.u.mem_read(x,24))
            if s.back.get(y,'')[:4]=='??_C' and a[:2]==b[:2]==b'\0\0': return True             # the empty text, wherever it stands
            return a.split(b'\0')[0]==b.split(b'\0')[0] and len(a.split(b'\0')[0])>0
        return False
def leaders(code,ln):
    L={0}
    for i in MD.disasm(code[:ln],0):
        if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type==capstone.x86.X86_OP_IMM:
            t=i.operands[0].imm
            if 0<=t<ln: L.add(t)
            if i.mnemonic!='jmp': L.add(i.address+i.size)
    return L
def pops(code):
    """what the function takes off the stack; None when it only ends in jumps"""
    last=None
    for i in MD.disasm(code,0):
        if i.mnemonic=='ret': last=i.operands[0].imm if i.operands else 0
    return last
def rkind(u):
    return 'void' if re.search(r'\bvoid (__thiscall|__cdecl|__fastcall|__stdcall)',u) or '::~' in u else 'bool' if re.search(r'\bbool (__|const)',u) else 'st' if re.search(r'\b(float|double) __',u) else 'eax'
def compare(E,home,oname,name,hb,cb,kind,mut=None,seeds=SEEDS):
    try: e,end,unk=E.link(oname,name)
    except(MemoryError,KeyError) as x: return 'undecided',0,'0/1 0/1','cannot link'
    if mut: mut(E,e,cb); E.u.ctl_flush_tb()
    npop=pops(hb); cpop=pops(cb); hr=(home,home+len(hb)); cr=(e,e+len(cb)); used=0; HB=set();CB=set(); diff=None; dead=None; nd=0; dt=name[:3]=='??1' or name[:4] in('??_G','??_E'); why=C.Counter()
    if npop is not None and cpop is not None and cpop!=npop: return 'differs',0,'0/1 0/1','pops %d not %d'%(cpop,npop)
    if npop is None: npop=cpop or 0
    K_=None; E.watch(home,len(hb)); E.u.ctl_flush_tb()
    sk=0
    for sd in range(seeds):
        if sk and sd<40: continue
        if sk and used==0 and 52<sd<60: continue
        for k in ((K_,) if K_ is not None else (0,4,8,12,16)):
            h=E.run(home,hr,npop,sd,k)
            if h[1] or not any(x[0]=='call' for x in h[2]): break
        if not h[1]:
            why['retail '+h[0]]+=1
            if used==0 and sd==14: sk=1                      # nothing usable among 15: try the vector-like memories only
            continue
        if any(x[0]=='call' for x in h[2]): K_=k
        c=E.run(e,cr,npop,sd,k)
        used+=1; HB|=h[7]; CB|=c[7]; d=None
        if not c[1]: d='copy ends: '+c[0]
        elif len(h[2])!=len(c[2]) or not all(len(p)==len(q) and p[0]==q[0] and all(E.same(x,y) for x,y in zip(p[1:],q[1:])) for p,q in zip(h[2],c[2])):
            i=next((i for i,(p,q) in enumerate(zip(h[2],c[2])) if p!=q),min(len(h[2]),len(c[2])))
            f=lambda l:' '.join(x if isinstance(x,str) else hex(x) for x in l[i]) if i<len(l) else 'nothing'
            if i<min(len(h[2]),len(c[2])) and len(h[2])==len(c[2]) and all(p[:2]==q[:2] and len(p)==len(q) and all(E.same(x,y) for x,y in zip(p[3:],q[3:])) and (p[2:3]==q[2:3] or 0x77 in p[2:3]+q[2:3] or len(p)>3) for p,q in zip(h[2],c[2])): pass
            else: d='calls: retail %s, copy %s'%(f(h[2]),f(c[2]))
        else:
            for a in sorted(set(h[3])|set(c[3])):
                g=lambda m: struct.unpack('<I',m[a])[0] if a in m else None
                x,y=g(h[3]),g(c[3])
                if x is None or y is None:
                    if (ARE<=a<ARE+ASZ): o=struct.unpack_from('<I',E.arena,a-ARE)[0]
                    elif HEAP<=a: o=struct.unpack_from('<I',E.heap0,(a-HEAP)%0x1000)[0]
                    elif IB<=a<IB+E.isz-4: o=struct.unpack_from('<I',E.im,a-IB)[0]
                    else: continue
                    x=o if x is None else x; y=o if y is None else y
                if dt and E.this<=a<E.this+0x400 and not E.same(x,y): dead=dead or 'this+%x: retail %x, copy %x'%(a-E.this,x,y); continue
                if not E.same(x,y): d='memory %s: retail %x, copy %x%s'%(('this+%x'%(a-E.this) if E.this<=a<E.this+0x400 else hex(a)),x,y,' ('+E.back[y]+')' if y in E.back else ''); break
            if not d and kind!='void':
                if kind=='bool' and bool(h[4]&0xff)!=bool(c[4]&0xff): d='returns %x, copy %x'%(h[4]&255,c[4]&255)
                if kind=='eax' and not E.same(h[4],c[4]): d='returns %x, copy %x'%(h[4],c[4])
                if kind=='st' and h[6]!=c[6]: d='returns another float'
        if d: nd+=1; diff=diff or d
    cl=leaders(cb,len(cb)); hl=leaders(hb,len(hb)); cov='%d/%d %d/%d'%(len(HB&hl),len(hl),len(CB&cl),len(cl))
    if not used: return 'undecided',0,cov,'no usable run '+str(dict(why))
    if diff: return 'differs',used,cov,('%d of %d: '%(nd,used)+diff+(' [open: %s]'%unk[0][:60] if unk else ''))
    if dead: return 'same_dead',used,cov,'only the dead object: '+dead
    return 'same',used,cov,('open: '+unk[0][:60] if unk else '')
if __name__=='__main__':
    D,home,self_,par=pickle.load(open(H+'work/all.pkl','rb')); R,fl=pickle.load(open(H+'work/copy.pkl','rb'))
    G=C.defaultdict(list)
    for r in R:
        if r[3] in('other bytes','other names'): G[(r[0],r[4])].append(r[2])
    only=sys.argv[sys.argv.index('--only')+1] if '--only' in sys.argv else ''
    KS=[k for k in sorted(G,key=lambda k:-len(G[k])) if only in k[0]]
    U=sorted({k[0] for k in KS}); und={}
    for blk in subprocess.run(['llvm-undname'],input='\n'.join(U)+'\n',capture_output=True,text=True).stdout.split('\n\n'):
        w=blk.strip().split('\n')
        if len(w)>1: und[w[0]]=w[1]
    E=Emu()
    SA=C.defaultdict(list)
    for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
        a,n=l.rstrip('\n').split('\t')[:2]; SA[n].append(a)
    def do(k,mut=None):
        n=k[0]; x=D[n][G[k][0]]; h=D[n][home[n]]; a=int(SA[n][0] if len(SA[n])==1 else home[n],16)
        return compare(E,a,G[k][0],n,E.im[a-IB:a-IB+len(h[0])],x[0],rkind(und.get(n,'')),mut)
    if '--test' in sys.argv:
        random.seed(5); done=C.Counter(); miss=[]
        for k in random.sample(KS,min(len(KS),900)):
            if sum(done.values())>=150: break
            r=do(k); a,b=r[2].split()[1].split('/')
            if r[0]!='same' or a!=b: continue
            cb=D[k[0]][G[k][0]][0]; I=list(MD.disasm(cb,0)); rel={t[0] for t in D[k[0]][G[k][0]][1]}
            J=[('branch',i.address) for i in I if i.bytes[0]&0xf0==0x70]+[('constant',i.address+i.size-1) for i in I if i.bytes[0] in(0x83,0x8b,0x89) and i.size==3 and i.address+i.size-4 not in rel]+[('call',i.address+1) for i in I if i.bytes[0]==0xe8]
            if not J: continue
            kind,p=random.choice(J)
            def mut(E,e,cb,kind=kind,p=p):
                if kind=='call': E.u.mem_write(e+p,struct.pack('<I',(0x401400-(e+p+4))&0xffffffff))
                else: E.u.mem_write(e+p,bytes([E.u.mem_read(e+p,1)[0]^(1 if kind=='branch' else 4)]))
            q=do(k,mut); done[kind]+=1
            if q[0]!='differs': miss.append((kind,k[0][:80],hex(p),q))
        print(sum(done.values()),'mistakes',dict(done),'not reported',len(miss)); [print('  ',m) for m in miss]; sys.exit()
    out_=H+('work/emu.tsv' if not only else 'work/emu_only.tsv'); old=[l for l in open(out_)] if '--resume' in sys.argv else []; old=[l for l in old if l.endswith('\n')]
    done={tuple(l.split('\t')[:2]) for l in old}; KS=[k for k in KS if k not in done]; out=open(out_,'w'); out.writelines(old); cnt=C.Counter(); cn=C.Counter()
    for k in KS:
        r=do(k); cnt[r[0]]+=1; cn[r[0]]+=len(G[k]); out.write('\t'.join(map(str,(k[0],k[1],len(G[k]),*r)))+'\n'); out.flush()
    print('shapes',cnt,'copies',cn)
