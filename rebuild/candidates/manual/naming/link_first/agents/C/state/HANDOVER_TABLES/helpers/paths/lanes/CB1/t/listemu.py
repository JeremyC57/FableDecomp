# listemu.py OBJ [OUTDIR]: directed test of the four std::list<long> copies on valid lists: a ring of 0 to 4 nodes of the size 12 (erase: 1 to 4),
# every tenth run malloc fails. emu_valid.py of account B does the runs, the comparison and the control; only the memory (make) is replaced.
import sys,os,random,struct,io,contextlib
W=os.environ['W']; sys.path.insert(0,W+'/rebuild/candidates/manual/naming/link_first/agents/B/state')
# one addition to the runs: in some of them malloc gives FFFFFFF8. The copies test the ADDRESS OF THE VALUE (node + 8) against 0, as placement new does; only this
# result of malloc makes it 0, so without it the jump of that test is never taken (malloc never returns it, a failing malloc returns 0: also run).
import types; P=W+'/rebuild/candidates/manual/naming/link_first/agents/B/state/emu_valid.py'; X=open(P).read(); M=types.ModuleType('ev'); M.__file__=P
a='eax=0 if s.mf else heap'; b='u.mem_map(0,0x10000,UC_PROT_READ|UC_PROT_WRITE);'; c="s.mf=seed%10==3 and RNG[0] in('insert','fillins','reserve','assign','tree')"; assert X.count(a)==X.count(b)==X.count(c)==1
X=X.replace(a,'eax={1:0,2:0xfffffff8}[s.mf] if s.mf else heap').replace(b,b+' u.mem_map(0xfffff000,0x1000,UC_PROT_READ|UC_PROT_WRITE);').replace(c,'s.mf={3:1,7:2}.get(seed%10,0)')
exec(compile(X,P,'exec'),M.__dict__)
class O: exe=os.environ['FABLE_EXE']; repo=W; name=None; len=None; spec=None; pairs=None; mem=None; mut=True
M.OPT=O; ARGS=None
def make(s,seed):
    s.fill(60+seed%30); r=random.Random(seed*7+1); q=bytearray(s.arena); A=M.ARE; args=list(s.args)
    def w(a,*v): struct.pack_into('<%dI'%len(v),q,a-A,*v)
    n=r.choice((1,2,3,4) if ARGS[-1]=='real' else (0,1,2,3,4)); c=[A+0x20000+0x40*r_ for r_ in r.sample(range(40),n+1)]
    for i,a in enumerate(c): w(a,c[(i+1)%(n+1)],c[i-1],r.getrandbits(32))
    this=A+0x2000; w(this,c[0]); x=A+0x1000; w(x,r.getrandbits(32))
    V={'ret':A+0x1400,'val':x,'node':r.choice(c),'real':r.choice(c[1:] or c)}
    for i,f in enumerate(ARGS): args[i]=V[f]
    return bytes(q),this,args,s.heap0 if hasattr(s,'heap0') else None
M_make=M.make
def make2(s,seed):
    a=M_make(s,seed); b=make(s,seed); return type(a[0])(b[0]),b[1],b[2],a[3]
M.make=make2
E=M.Emu(); E.F=M.funcs(sys.argv[1]); M.RNG=('tree',12,[],(1,['ret'])); M.SD=150
T=((0x429b02,['ret','real']),(0x429fe3,['val']),(0x42ab33,['ret','node','val']),(0x42b687,['val']))
import re,glob
for h,g in T:
    ARGS=g; E.seed=None; E.__dict__.pop('rc',None)
    nm=re.search(r'^// Leaf: *(\S+)',open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%08x.cpp'%h)[0]).read(),re.M)[1]
    M.show(E,sys.argv[1],h,nm,True)
