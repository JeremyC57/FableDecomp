"""tabcmp.py OBJ.. : every class table of the object against Fable.exe: each slot by name (self_symbols, reloc_bindings, Leaf lines of the HEAD tree, own functions of
the kit in $TABCMP_EXTRA (addr<TAB>symbol)), and the LENGTH: SHORT when Fable.exe has another function pointer behind our last slot."""
import os,sys,re,struct,collections,pickle,glob,time
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild'; C=S+'/lanes/CB2/tabcmp.pkl'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs-3: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
T0=0x401000; T1=SEC[0][1]+0x400000+SEC[0][0]
ref=G+'/oracles/self_symbols.tsv'
if not os.path.exists(C) or os.path.getmtime(C)<os.path.getmtime(ref):
    home=collections.defaultdict(set); own={}
    for l in open(ref,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0]): home[p[1]].add(int(p[0],16)); own[int(p[0],16)]=p[1]
    for l in open(G+'/oracles/reloc_bindings.tsv',errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[1]): home[p[0]].add(int(p[1],16))
    for f in glob.glob(G+'/src/compiled/*/*/*.cpp'):
        a=re.search(r'_(\w{8})\.cpp$',f)
        if a and a[1][0]=='0' and re.fullmatch('[0-9a-f]{8}',a[1]) and int(a[1],16) not in own:
            m=re.search(r'Leaf: ([?@_]\S+)',open(f,errors='replace').read(5000))
            if m: home[m[1]].add(int(a[1],16)); own[int(a[1],16)]=m[1]
    pickle.dump((dict(home),own),open(C,'wb'))
home,own=pickle.load(open(C,'rb')); home=collections.defaultdict(set,home)
if os.environ.get('TABCMP_EXTRA'):
    for l in open(os.environ['TABCMP_EXTRA']):
        p=l.rstrip('\n').split('\t'); a=int(p[0],16)
        if a in own: home[own[a]].discard(a)
        home[p[1]].add(a); own[a]=p[1]
rc=0
for obj in sys.argv[1:]:
    b=open(obj,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny
    def nm(i):
        q=b[sp+18*i:sp+18*i+8]
        if q[:4]==b'\0\0\0\0': x=st+struct.unpack('<I',q[4:])[0]; return b[x:b.index(b'\0',x)].decode()
        return q.rstrip(b'\0').decode()
    i=0; f=os.path.basename(obj)[-12:-4]
    while i<ny:
        name=nm(i); val,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8); i+=1+aux
        if not name.startswith('??_7') or sec<=0: continue
        hd=20+40*(sec-1); size,raw,rel=struct.unpack_from('<III',b,hd+16); nr=struct.unpack_from('<H',b,hd+32)[0]
        R={struct.unpack_from('<I',b,rel+10*j)[0]:struct.unpack_from('<I',b,rel+10*j+4)[0] for j in range(nr)}; cnt=(size-val)//4
        A=home.get(name,set())
        if len(A)!=1: print(f,name,'NOADDR' if not A else 'MANY '+','.join('%08x'%x for x in A),cnt); continue
        A=next(iter(A)); bad=[]; nohome=[]
        for s in range(cnt):
            w=nm(R[val+4*s]) if val+4*s in R else '?'; got=rd(A+4*s)
            if w=='__purecall':
                if got!=0xbfea08: bad.append('%d:PURE:%08x:%s'%(s,got or 0,own.get(got,'')))
                continue
            H=set(home.get(w,()))|(set(home.get('??_G'+w[4:],())) if w[:4]=='??_E' else set())
            if got in H: continue
            (bad if H else nohome).append('%d:%08x:%s'%(s,got or 0,w)+('' if H else ' [own '+own.get(got,'-')+']'))
        nx=rd(A+4*cnt); short=nx is not None and T0<=nx<T1
        rc|=bool(bad) or short
        print(f,name,'%08x'%A,cnt,'SHORT' if short else 'full','OK' if not bad else 'BAD '+' | '.join(bad),('NOHOME '+' | '.join(nohome)) if nohome else '')
sys.exit(rc)
