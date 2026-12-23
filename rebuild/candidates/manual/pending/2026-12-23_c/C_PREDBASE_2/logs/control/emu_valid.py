#!/usr/bin/env python3
"""emu_valid.py : does a differing copy do the same as the landed function? RS4's emulator on memory that FITS the function, with a full control.

WHY. RS4's tools/emu.py runs home and copy on made-up memory. Two weak points came out (2026-12-23):
 - a vector there can end before it begins, a list need not be a ring, a tree need not be ordered. A home and a copy that do the same on every real container can then
   come out as "differs" (0x00A96F00 in three rows: a false alarm); on the other side a loop or a growth path may never run, and "same" says little (0x0070AD20 in row
   0x0070B1C0: "same" on general memory with 2 of 5 blocks run, but on vectors that have elements the copy moves the vector's three words where retail calls operator=).
 - RS4 tried its deliberate mistakes on a sample. Here every branch, constant and call of the copy gets one, and each mistake that is not found is listed.
The machine itself (loading, linking by name, the runs, the comparison) is RS4's code, not changed. New: valid() and make(), the full control, the lists, the arguments.

NEEDS. python3 with unicorn and capstone; llvm-undname in the PATH (only for the return type; without it eax is compared). The program itself is passed as --exe
and only read. Names come from <repo>/rebuild/oracles/reloc_bindings.tsv and self_symbols.tsv.

CALL
  emu_valid.py --exe Fable.exe --repo REPO OBJ                                    list: every differing copy of a landed function in OBJ (general memories only)
  emu_valid.py --exe Fable.exe --repo REPO OBJ HOME [--mem M] [--mut]             one copy. HOME = address of the landed function, 8 hex digits
  options:  --name SYMBOL   exact decorated name of the copy, when the object has two (overloads!) or the tables do not know it
            --len N         length of the home, when following its code from the start is not enough (jump tables)
            --pairs FILE    head_pairs.json of the last respell_batch build: names of landed rows that have no line in self_symbols.tsv. Without it a copy of such a row is not listed
            --mut           the control: one mistake at every branch, constant / displacement and call of the copy
  emu_valid.py --exe Fable.exe --repo REPO --spec FILE                            many: lines HOME <tab> OBJ <tab> M or - <tab> SYMBOL or nothing; prints a table, control included
  example:  emu_valid.py --exe Fable.exe --repo . 00f3e120.obj 00a96f00 --mem fillins:6 --mut
            (copy/home bytes, verdict, runs, blocks run in home and in copy, mistakes found of all)

--mem M = MODE:SIZE[:MORE]   60 (with --spec 120) runs on memory that fits, in place of RS4's 90 general ones. SIZE = bytes of one element. MORE = parts of an element that must be valid too: OFF/ELEM = a vector at offset OFF
with elements of ELEM bytes, OFF/0 = a counted pointer (object, counter) at OFF; several with commas.
  a vector at `this`, sizes 0 to 4, with or without storage, with or without room (stack arguments after the name):
    vec      member function without arguments        copy     other vector                       assign   other vector (shorter, longer, empty, the same one)
    insert   _M_insert_overflow(pos, value, tag, n, at_end), one run in ten with malloc failing          fillins  _M_fill_insert(pos, n, value)      reserve  n
  free functions, first = ecx, last = edx:
    range    result (raw memory), value               over     result (valid elements, also overlapping), value         aux      _Destroy: tag
    fill     first = ecx, n = edx, value (raw memory)
  the same as cdecl:  crange first, last, result      cfill first, n, value      caux first, last, tag
  vecdtor   ??_I, the compiler's vector destructor helper, __stdcall (first, size, count, destructor): count -1 to 6, SIZE and other sizes, the destructor a far address, so
            every call is recorded with its `this`. Here the control also spoils `call [ebp+x]`, `push [ebp+x]` and the last byte of every imul, inc, dec, add and sub
            (the other modes keep their control, so that their published numbers stay)
  lists:    list     `this` = list, value; a ring of 0 to 4 nodes            listfind  find(first, last, value), result = ecx, value = edx, node value = counted pointer
  streams:  persist  member of CPersistContext, value (mode 0 to 5; the calls into the stream are compared)
  trees:    tree:SIZE[/WORDS]:ARGS[:MORE]   `this` = _Rb_tree of 0 to 9 nodes, ordered and coloured as real insertions leave it. SIZE = bytes of the value, its first WORDS words
            are the key (compared word by word, small numbers, so signed or not makes no difference; no text keys). ARGS = the stack arguments, with commas:
            ret (place for a result)  key (a value; its key is in the tree or not)  node (any node or the end)  real (a node, never the end)  end  root  null  tree (another tree)
            Example: insert_unique(value) that returns a pair is  tree:4:ret,key ; erase(iterator)  tree:4:real ; _M_erase(node)  tree:4:root
  Not there: text keys, hash tables, deques, elements with virtual functions of their own. Such a copy needs its own directed test.

READING IT. "same" counts as shown when every block of home and copy ran and every mistake was found, or each one that was not is explained as changing nothing. Usual reasons:
the address of an empty tag object (lea ..., [esp+x] before a call that never reads it); a word that is written again before the function ends (zero first, then the value).
A block that never ran needs a reason from the code (for example allocate(0) behind a test that excludes 0). "differs" with a wrong MODE or SIZE means nothing: check first
that the arguments are the function's. "open: NAME" = a callee no table knows; it is recorded as a call to a made-up address, and a home that calls the same function then differs."""
import sys,os,re,json,struct,random,subprocess,hashlib,argparse,collections as C
from unicorn import *; from unicorn.x86_const import *
import capstone
MD=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); MD.detail=True
IB=0x400000; CODE,STK,ARE,HEAP=0x20000000,0x30000000,0x40000000,0x60000000; ASZ=0x40000; SENT=0x7fff0000
NEWN={'??2@YAPAXI@Z','_malloc','??_U@YAPAXI@Z'}; DELN={'??3@YAXPAX@Z','_free','??_V@YAXPAX@Z'}
OPT=None; RNG=None; SD=90
AN=lambda n: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
# ---- names: one address for a name, from the repository's tables
HOMES=C.defaultdict(set); _N=None
def names():
    global _N
    if _N is not None: return _N
    A=C.defaultdict(set); S={}; O=OPT.repo+'/rebuild/oracles/'
    for l in open(O+'reloc_bindings.tsv',encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('(0x)?[0-9a-fA-F]{8}',q[1]): A[q[0]].add(int(q[1],16))
    for l in open(O+'self_symbols.tsv',encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.fullmatch('(0x)?[0-9a-fA-F]{8}',q[0]) and q[1] not in('','-'): S.setdefault(q[1],int(q[0],16)); HOMES[AN(q[1])].add(int(q[0],16))
    if OPT.pairs:                                         # own names as a build measured them: rows without a line in self_symbols.tsv (0x0042AAB3) are homes too
        for k,n in json.load(open(OPT.pairs))['pairs'].items():
            if k.endswith('#self') and isinstance(n,str) and n not in('','-'): S.setdefault(n,int(k[:8],16)); HOMES[AN(n)].add(int(k[:8],16))
    for n,a in A.items(): HOMES[AN(n)]|=a
    M={n:min(a) for n,a in A.items() if len(a)==1}
    for n,a in S.items():
        if n not in A: M.setdefault(n,a)
    # malloc and free are import thunks, new and delete are the two CRT functions of this one program
    for n,a in(('_malloc',0xbfea0e),('_free',0xbfea14),('??2@YAPAXI@Z',0xbfea08),('??3@YAXPAX@Z',0xbfe9bc)): M[n]=a
    _N=M; return M
# ---- RS4 copies2.py: the object reader
class Ob:
    def __init__(s,p):
        b=s.b=open(p,'rb').read(); ns,_,ps,n=struct.unpack_from('<HIII',b,2); st=ps+18*n
        nm=lambda x: b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0] if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0')
        s.N={}; s.sel={}; s.assoc=C.defaultdict(set); s.ext={}; s.per=C.defaultdict(list); s.syms=[]; s.stat=[]; i=0
        while i<n:
            o=ps+18*i; v,sc,t,c,a=struct.unpack_from('<IhHBB',b,o+8); m=nm(b[o:o+8]); s.N[i]=(m,sc,v,c)
            if sc>0 and c==3 and v==0 and a and m[:1]==b'.':
                num,sl=struct.unpack_from('<HB',b,o+18+12); s.sel[sc]=sl
                if sl==5: s.assoc[num].add(sc)
            if sc>0 and c==2: s.ext.setdefault(m,(sc,v)); s.per[sc].append(v); s.syms.append((sc,v,m))
            if sc>0 and c==3 and t==0x20: s.stat.append((sc,v,m)); s.per[sc].append(v)
            i+=1+a
        s.sec=[struct.unpack_from('<8sIIIIIIHHI',b,20+40*k) for k in range(ns)]
        s.memo={}
    def rel(s,k):
        h=s.sec[k-1]
        return [struct.unpack_from('<IIH',s.b,h[5]+10*i) for i in range(h[7])] if not h[8]==0 or h[7] else []
    def size(s,k): return s.sec[k-1][3]
    def data(s,k):
        h=s.sec[k-1]; return s.b[h[4]:h[4]+h[3]] if h[4] else b'\0'*h[3]
    def end(s,k,v): return min([x for x in s.per[k] if x>v] or [s.size(k)])
# ---- memory that fits
def seedlist(mut): return range(90,SD) if RNG else range(SD)    # with --mem only memory that fits: a mistake that shows only on an impossible container is not counted as found
def rbtree(r,keys):
    """colour, parent, left, right of every node after insertions in random order (nodes are numbers from 0; -1 = none)"""
    T={}; root=-1; o=list(range(len(keys))); r.shuffle(o)
    def rot(x,a,b):                                      # a: the side x goes down to
        nonlocal root
        y=T[x][b]; T[x][b]=T[y][a]; p=T[x]['p']
        if T[y][a]>=0: T[T[y][a]]['p']=x
        T[y]['p']=p
        if p<0: root=y
        else: T[p]['l' if T[p]['l']==x else 'r']=y
        T[y][a]=x; T[x]['p']=y
    for k in o:
        p=-1; x=root
        while x>=0: p=x; x=T[x]['l' if keys[k]<keys[x] else 'r']
        T[k]={'p':p,'l':-1,'r':-1,'red':1}
        if p<0: root=k
        else: T[p]['l' if keys[k]<keys[p] else 'r']=k
        x=k
        while x!=root and T[T[x]['p']]['red']:
            p=T[x]['p']; g=T[p]['p']; a,b=('l','r') if T[g]['l']==p else ('r','l'); u=T[g][b]
            if u>=0 and T[u]['red']: T[p]['red']=T[u]['red']=0; T[g]['red']=1; x=g; continue
            if T[p][b]==x: x=p; rot(x,a,b); p=T[x]['p']
            T[p]['red']=0; T[g]['red']=1; rot(g,b,a)
        T[root]['red']=0
    return T,root
def valid(s,seed):
    if s.seed!=seed:
        ck=(repr(RNG),seed); rc=s.__dict__.setdefault('rc',{})
        if ck not in rc:
            if len(rc)>200: rc.clear()
            rc[ck]=make(s,seed)
        s.arena,s.this,s.args,s.heap0=rc[ck]; s.u.mem_write(ARE,s.arena); s.seed=seed
    s.mf=seed%10==3 and RNG[0] in('insert','fillins','reserve','assign','tree')        # malloc fails (page 0 can be written here): the null tests of placement new
def make(s,seed):
    s.fill(60+seed%30); r=random.Random(seed*7+1); mode,st,vs,extra=RNG; q=bytearray(s.arena); A=ARE; b=A+0x20000; args=list(s.args)
    def w(a,*v): struct.pack_into('<%dI'%len(v),q,a-A,*v)
    n=r.choice((0,1,2,3,4)); cap=n+r.choice((0,0,1,3)); hp=[A+0x28000]; cps=[]
    def elem(a):
        for i in range(0,st-st%4,4): w(a+i,r.choice((0,1,2,5,0x3f800000,r.getrandbits(16))))
        for off,es in vs:
            if es==0:                                    # counted pointer: object with a table of far addresses, counter 1 to 3; now and then the same object again, or none
                if r.random()<.25: w(a+off,0,0); continue
                if cps and r.random()<.3: w(a+off,*r.choice(cps)); continue
                o=hp[0]; hp[0]+=0x60; w(o,o+0x20,7,8,9); w(o+0x20,*[0x71000000+16*i for i in range(8)]); w(o+0x40,r.choice((1,2,2,3))); cps.append((o,o+0x40)); w(a+off,o,o+0x40); continue
            k=r.choice((0,1,2,3)); c=k+r.choice((0,0,2)); v=hp[0] if c else 0; hp[0]+=c*es+16; w(a+off,v,v+k*es if c else 0,v+c*es if c else 0)
    for i in range(12): elem(b+i*st)
    x=A+0x1000; elem(x); y=A+0x1800; elem(y); this=b
    z=n==1 and r.random()<.5                             # one element constructed at 0: the null test of placement new
    if mode=='range': args[0]=0 if z else A+0x30000; args[1]=y; args[8]=b+n*st; args[2]=x
    elif mode=='over':                                   # valid elements at the destination; every third time first, last and result lie in one array
        args[8]=b+n*st; args[1]=y; args[0]=b+r.randrange(4)*st if seed%3==0 else b+6*st
    elif mode=='crange': args[0:4]=[b,b+n*st,0 if z else A+0x30000,y]
    elif mode=='cfill': args[0:4]=[0 if z else b,n,x,y]
    elif mode=='caux': args[0:3]=[b,b+n*st,y]
    elif mode=='vecdtor': args[0:4]=[b,r.choice((st,st,1,12,20,0x44)),r.choice((0,1,1,2,3,4,6,0xffffffff)),0x71000100]
    elif mode=='fill': this=0 if z else b; args[8]=n; args[0]=x; args[1]=y
    elif mode=='aux': args[8]=b+n*st; args[0]=y
    elif mode in('list','listfind'):
        c=[b+0x40*i for i in range(n+1)]; th=[A+0xA000+0x80*i for i in range(4)]; this=A+0x2000
        for i,a in enumerate(c): w(a,c[(i+1)%(n+1)],c[i-1],*((0x71000100,r.choice(th)) if mode=='listfind' else (r.choice((0,x,y)),)))
        if mode=='list': w(this,b); args[0]=x
        else:
            for a in th: w(a,0x71000200)
            w(A+0x9000,r.choice(th+[0])); args[0]=c[1%(n+1)] if r.random()<.6 else r.choice(c); args[1]=c[0]; args[8]=A+0x9000
    elif mode=='persist':                                # CPersistContext: mode at +18, streams at +24 / +28 whose class table leads to far addresses (recorded as calls)
        this=A+0x2000; o=A+0x9000
        for i in range(2): w(o+0x80*i,A+0x9200,*[r.choice((0,0,1,4,A+0x9400)) for _ in range(20)])
        w(A+0x9200,*[0x71000000+16*i for i in range(24)]); w(this+0x18,seed%6); w(this+0x24,o,o+0x80); args[0]=x; args[1]=y
    elif mode=='tree':
        kw,al=extra
        def tree(t,h,at):                                # tree object at t, header node at h, nodes from `at`
            m=r.choice((0,1,1,2,3,4,5,6,7,9)); K=set()
            while len(K)<m: K.add(tuple(2*r.randrange(12 if kw==1 else 4)+1 for _ in range(kw)))
            K=sorted(K); T,root=rbtree(r,K); a=lambda i: at+i*((16+st+15)&~15) if i>=0 else 0
            for i,k in enumerate(K): elem(a(i)+16); w(a(i)+16,*k); w(a(i),1-T[i]['red'],a(T[i]['p']) if T[i]['p']>=0 else h,a(T[i]['l']),a(T[i]['r']))
            w(h,0,a(root),a(0) if K else h,a(len(K)-1) if K else h); w(t,h,len(K),0); return K,[a(i) for i in range(len(K))],a(root)
        this=A+0x2000; h=A+0x3000; K,nodes,root=tree(this,h,A+0x20000); tree(A+0x2040,A+0x3100,A+0x24000)
        k=list(r.choice(K)) if K and r.random()<.5 else [r.randrange(26 if kw==1 else 9) for _ in range(kw)]
        w(y,*k); V={'ret':A+0x1400,'key':y,'node':r.choice(nodes+[h]),'real':r.choice(nodes or [h]),'end':h,'root':root,'null':0,'tree':A+0x2040}
        for i,f in enumerate(al): args[i]=V[f]
    else:
        this=A+0x2000+4*(seed%2); nul=cap==0 or seed%15==1; b_=b                                                 # also a vector without storage
        if nul: n=cap=b=0
        w(this,b,b+n*st,b+cap*st); j=r.randrange(n+1)
        if mode=='insert':
            args[0:5]=[b+j*st,x,y,r.choice((1,1,1,2,3,5,0)),r.choice((0,1))]
            if seed%30==1: args[3]=0                      # nothing to store: allocate(0)
            if seed%10==3: b=b_; w(this,b,b+2*st,b+2*st); args[0]=b+st*(seed%30==13); args[3]=1+(seed%30==23)
        elif mode=='fillins': args[0:3]=[b+j*st,r.choice((0,1,2,3)),x]
        elif mode=='reserve':
            args[0]=r.choice((0,1,2,3,5,9))
            if seed%10==3: b=b_; args[0]=9; w(this,b,b+2*st,b+2*st)
        elif mode=='assign':
            m=r.choice((0,1,2,3,4,5)); c=b_+0x3000; [elem(c+i*st) for i in range(m)]; args[0]=A+0x2040 if r.random()<.85 else this
            w(A+0x2040,c if m else 0,c+m*st if m else 0,c+(m+1)*st if m else 0)
            if seed%10==3: b=b_; args[0]=A+0x2040; w(this,b,b,b); m=2; [elem(c+i*st) for i in range(m)]; w(A+0x2040,c,c+m*st,c+m*st)
        elif mode=='copy': args[0]=A+0x2040; w(A+0x2040,b,b+n*st,b+cap*st)
        elif mode!='vec': sys.exit('unknown mode '+mode)
    return bytes(q),this,args,s.heap0
# ---- RS4 emu.py: the machine
class Emu:
    def __init__(s):
        s.N=names(); s.new={s.N[n]:n for n in NEWN if n in s.N}; s.dele={s.N[n]:n for n in DELN if n in s.N}; b=open(OPT.exe,'rb').read(); pe=struct.unpack_from('<I',b,60)[0]; ns=struct.unpack_from('<H',b,pe+6)[0]; so=pe+24+struct.unpack_from('<H',b,pe+20)[0]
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
        s.obs={}; s.seed=None; s.defs={}; s.fc={}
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
        s.mf=0
        if RNG and seed>=90: return valid(s,seed)          # memory that fits the function: see valid()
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
            elif ip in s.new: ev.append((s.new[ip],a0)); eax=0 if s.mf else heap; pop=0; u.mem_write(heap,s.heap0); heap+=0x1000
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
            s.obs[o]=Ob(o)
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
def compare(E,home,oname,name,hb,cb,kind,mut=None):
    try: e,end,unk=E.link(oname,name)
    except(MemoryError,KeyError) as x: return 'undecided',0,'0/1 0/1','cannot link'
    if mut: mut(E,e,cb); E.u.ctl_flush_tb()
    npop=pops(hb); cpop=pops(cb); hr=(home,home+len(hb)); cr=(e,e+len(cb)); used=0; HB=set();CB=set(); diff=None; dead=None; nd=0; dt=name[:3]=='??1' or name[:4] in('??_G','??_E'); why=C.Counter()
    if npop is not None and cpop is not None and cpop!=npop: return 'differs',0,'0/1 0/1','pops %d not %d'%(cpop,npop)
    if npop is None: npop=cpop or 0
    K_=None; E.watch(home,len(hb)); E.u.ctl_flush_tb()
    sk=0
    for sd in seedlist(mut):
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
        if d and mut: break
    cl=leaders(cb,len(cb)); hl=leaders(hb,len(hb)); cov='%d/%d %d/%d'%(len(HB&hl),len(hl),len(CB&cl),len(cl))+('' if hl<=HB else ' home not reached: '+' '.join('+%x'%x for x in sorted(hl-HB)))+('' if cl<=CB else ' copy not reached: '+' '.join('+%x'%x for x in sorted(cl-CB)))
    if not used: return 'undecided',0,cov,'no usable run '+str(dict(why))
    if diff: return 'differs',used,cov,('%d of %d: '%(nd,used)+diff+(' [open: %s]'%unk[0][:60] if unk else ''))
    if dead: return 'same_dead',used,cov,'only the dead object: '+dead
    return 'same',used,cov,('open: '+unk[0][:60] if unk else '')
# ---- lists, control, command line
def und(n):
    try: return subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    except OSError: return ''
def funcs(p):
    """functions of an object: name -> (bytes without the filling at the end, offsets of the address fields)"""
    o=Ob(p); F={}
    for m,(k,v) in o.ext.items():
        if not o.sec[k-1][9]&0x20: continue
        e=o.end(k,v); b=o.data(k)[v:e]
        while b and b[-1] in(0x90,0xcc): b=b[:-1]
        if b: F[m.decode('latin1')]=(bytes(b),{a-v for a,si,ty in o.rel(k) if v<=a<e})
    return F
def differs(E,c,rel,a):
    r=bytearray(E.im[a-IB:a-IB+len(c)]); c=bytearray(c)
    if len(r)!=len(c): return True
    for o in rel: r[o:o+4]=c[o:o+4]=b'\0'*4
    return r!=c
def homelen(E,a):
    """length of a retail function: follow the code from its start (jumps that stay near), last byte reached"""
    if OPT.len: return OPT.len
    buf=E.im[a-IB:a-IB+0x3000]; todo=[0]; seen=set(); end=0
    while todo:
        o=todo.pop()
        while o not in seen and 0<=o<len(buf)-16:
            i=next(MD.disasm(buf[o:o+16],a+o),None)
            if not i: break
            seen.add(o); end=max(end,o+i.size); m=i.mnemonic
            if m[0]=='j' and i.operands and i.operands[0].type==2:
                t=i.operands[0].imm-a
                if 0<=t<0x3000 and(m!='jmp' or t<=end+64): todo.append(t)
            if m in('ret','jmp','int3'): break
            o+=i.size
    return end
def mem(t):
    global RNG,SD
    if not t or t=='-': RNG=None; SD=90; return
    q=t.split(':'); vs=lambda x:[tuple(int(z,0) for z in v.split('/')) for v in x.split(',') if v]
    if q[0]=='tree': z=(q[1]+'/1').split('/'); RNG=('tree',int(z[0],0),vs(q[3]) if len(q)>3 else [],(int(z[1]),[x for x in q[2].split(',') if x]))
    else: RNG=(q[0],int(q[1],0),vs(q[2]) if len(q)>2 else [],None)
    SD=210 if OPT.spec else 150
def pick(F,h):
    n=[x for x in F if h in HOMES.get(AN(x),())]
    if len(n)>1: sys.exit('several copies, give --name:\n'+'\n'.join(n))
    return n[0] if n else sys.exit('no function in this object has a name of %08x; give --name'%h)
def one(E,obj,h,name,mut=None):
    c,rel=E.F[name]; n=homelen(E,h); return compare(E,h,obj,name,E.im[h-IB:h-IB+n],c,rkind(und(name)),mut),len(c),n
def control(E,obj,h,name):
    cb,rel=E.F[name]; I=list(MD.disasm(cb,0)); D={i.address:'%s %s'%(i.mnemonic,i.op_str) for i in I}
    vd=RNG and RNG[0]=='vecdtor'
    J=[('branch',i.address,i.address) for i in I if i.bytes[0]&0xf0==0x70 or i.bytes[0]==0x0f and i.bytes[1]&0xf0==0x80]
    J+=[('constant',i.address+i.size-1,i.address) for i in I if (i.bytes[0] in(0x83,0x8b,0x89,0x8d,0x3b,0x39) or vd and i.bytes[0]==0xff) and i.size in(3,4) and i.address+i.size-4 not in rel and(i.disp or i.bytes[0]==0x83)]
    J+=[('call',i.address+1,i.address) for i in I if i.bytes[0]==0xe8]
    if vd: J+=[('register',i.address+i.size-1,i.address) for i in I if i.mnemonic in('imul','inc','dec','add','sub')]
    ok=0; miss=[]
    for kind,p,a in J:
        def mut(E,e,cb,kind=kind,p=p,a=a):
            if kind=='call': E.u.mem_write(e+p,struct.pack('<I',(0x401400-(e+p+4))&0xffffffff))
            elif kind=='branch': k=a+1 if cb[a]==0x0f else a; E.u.mem_write(e+k,bytes([cb[k]^1]))
            elif kind=='register': E.u.mem_write(e+p,bytes([cb[p]^1]))
            else: E.u.mem_write(e+p,bytes([E.u.mem_read(e+p,1)[0]^4]))
        if one(E,obj,h,name,mut)[0][0]=='differs': ok+=1
        else: miss.append('%s +%x %s'%(kind,a,D[a]))
    return ok,len(J),miss
def show(E,obj,h,name,ctl,tab=False):
    (v,used,cov,why),c,n=one(E,obj,h,name); a,b=cov.split(' ')[:2]; m=control(E,obj,h,name) if ctl else None
    if tab: print('%08x'%h,obj,'%d/%d'%(c,n),v,used,cov,'%d/%d'%m[:2],' ; '.join(m[2]),why,name,sep='\t',flush=True); return
    print('%08x  %d/%d  %s  %d runs  blocks home %s copy %s%s  %s  %s'%(h,c,n,v,used,a,b,cov[len(a)+len(b)+1:],why,name[:100]))
    if m: print('   mistakes found %d of %d'%m[:2],*('not found: '+x for x in m[2]),sep='\n   ')
def main():
    global OPT
    p=argparse.ArgumentParser(description='see the head of this file'); p.add_argument('--exe',required=True); p.add_argument('--repo',default='.'); p.add_argument('obj',nargs='?'); p.add_argument('home',nargs='?')
    p.add_argument('--mem'); p.add_argument('--name'); p.add_argument('--len',type=int); p.add_argument('--mut',action='store_true'); p.add_argument('--spec'); p.add_argument('--pairs'); OPT=p.parse_args()
    E=Emu()
    if OPT.spec:
        print('home\tobject\tbytes_copy_home\tbehaviour\truns\tblocks_home_copy\tmistakes_found_tried\tnot_found\tnote\tsymbol')
        for l in open(OPT.spec):
            q=(l.rstrip('\n').split('\t')+['']*4)[:4]
            if not q[0]: continue
            mem(q[2]); E.seed=None; E.F=funcs(q[1]); h=int(q[0],16); show(E,q[1],h,q[3] or pick(E.F,h),True,True)
        return
    if not OPT.obj: p.error('an object file or --spec is needed')
    E.F=F=funcs(OPT.obj); mem(OPT.mem)
    if OPT.home: h=int(OPT.home,16); return show(E,OPT.obj,h,OPT.name or pick(F,h),OPT.mut)
    for n,(c,rel) in F.items():
        t=HOMES.get(AN(n),())
        if t and '$E' not in n and all(differs(E,c,rel,a) for a in t): show(E,OPT.obj,min(t),n,OPT.mut)
if __name__=='__main__': main()
