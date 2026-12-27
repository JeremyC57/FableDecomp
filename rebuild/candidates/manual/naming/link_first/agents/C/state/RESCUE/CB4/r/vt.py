"""vt.py OBJ... : every class table of an object against Fable.exe, slot by slot and in length. TABLE name addr ours/retail ; then the slots that differ:
OTHER PURE STUB = wrong call, NOHOME = our name belongs to no landed row (the landed name is printed), SHORT = the game has more slots. vt.py -t VA prints a table of the game."""
import sys,struct,re,collections,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb4_t/rebuild/oracles/'
d=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs-3: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
T0,T1=SEC[0][1]+0x400000,SEC[0][1]+0x400000+SEC[0][0]
home=collections.defaultdict(set); bind=collections.defaultdict(set); selfof={}; tabs=set()
for l in open(W+'self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0]): home[p[1]].add(int(p[0],16)); selfof[int(p[0],16)]=p[1]
for l in open(W+'reloc_bindings.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[1]):
        bind[p[0]].add(int(p[1],16))
        if p[0].startswith('??_7'): tabs.add(int(p[1],16))
import glob,pickle
C=S+'lanes/CB4/r/vt_leaf.pkl'       # address -> name of the Leaf line, for rows without a self line
if not os.path.exists(C):
    q={}
    for f in glob.glob(S+'wt_cb4_t/rebuild/src/compiled/*/*/*.cpp'):
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f); y=m and re.search(r'^// Leaf: (\S+)',open(f,errors='replace').read(8000),re.M)
        if y and y[1][0] in '?@_': q[int(m[1],16)]=y[1]
    pickle.dump(q,open(C,'wb'))
for a,s in pickle.load(open(C,'rb')).items():
    if a not in selfof: home[s].add(a); selfof[a]=s
for f in glob.glob(S+'lanes/CB4/r/vt_names.txt'):       # address=name of homes that a kit of mine corrects
    for l in open(f):
        if '=' in l: a,s=l.strip().split('=',1); home[s].add(int(a,16)); selfof[int(a,16)]=s
def size(A):
    k=0
    while T0<=(rd(A+4*k) or 0)<T1 and not(k and A+4*k in tabs): k+=1
    return k
def read(obj):
    b=open(obj,'rb').read(); nsy=struct.unpack_from('<I',b,12)[0]; sp=struct.unpack_from('<I',b,8)[0]; st=sp+18*nsy
    def nm(i):
        q=b[sp+18*i:sp+18*i+8]
        if q[:4]==b'\0\0\0\0': x=st+struct.unpack('<I',q[4:])[0]; return b[x:b.index(b'\0',x)].decode()
        return q.rstrip(b'\0').decode()
    i=0
    while i<nsy:
        name=nm(i); val,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8); i+=1+aux
        if not name.startswith('??_7') or sec<=0: continue
        hd=20+40*(sec-1); sz,raw,rel=struct.unpack_from('<III',b,hd+16); nr=struct.unpack_from('<H',b,hd+32)[0]
        R={struct.unpack_from('<I',b,rel+10*j)[0]:struct.unpack_from('<I',b,rel+10*j+4)[0] for j in range(nr)}
        yield name,[nm(R[val+4*s]) if val+4*s in R else '?' for s in range((sz-val)//4)]
def check(obj,out=print,quiet=False):
    bad=0
    for name,sl in read(obj):
        A=bind.get(name)
        if not A or len(A)>1: out('  TABLE',name,'NO ADDRESS' if not A else 'SEVERAL '+','.join('%08x'%x for x in A),len(sl)); continue
        A=next(iter(A)); r=[]
        for s,w in enumerate(sl):
            got=rd(A+4*s)
            if w=='__purecall':
                if got!=0xbfea08: r.append(('PURE',s,got,w))
                continue
            H=home.get(w,set())|(home.get(w.replace('??_E','??_G',1),set()) if w[:4]=='??_E' else set())|bind.get(w,set())
            if got in H: continue
            r.append(('STUB' if got==0xbfea08 else 'OTHER' if H else 'NOHOME',s,got,w))
        z=size(A); out('  TABLE',name,'%08x'%A,f'{len(sl)}/{z}','OK' if not r and z==len(sl) else 'SHORT' if not r else 'BAD'); bad+=bool([x for x in r if x[0]!='NOHOME'])
        if not quiet:
            for k,s,g,w in r: out(f'    {k} slot {s} {g:08x} landed {selfof.get(g,"-")}  ours {w}')
    return bad
if __name__=='__main__':
    if sys.argv[1]=='-t':
        A=int(sys.argv[2],16)
        for k in range(size(A)): g=rd(A+4*k); print(k,'%08x'%g,selfof.get(g,'-' if g!=0xbfea08 else '__purecall'))
    else:
        for ob in sys.argv[1:]: print(os.path.basename(ob)[:-4]); check(ob)
