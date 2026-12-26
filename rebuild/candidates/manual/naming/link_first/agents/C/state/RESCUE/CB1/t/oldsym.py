"""oldsym.py TOKEN TREE PTLIST OUTDIR: (condition 2 of A, 26 Dec 14:15) every row of TREE outside PTLIST whose source or a header it reaches holds TOKEN is compiled with its catalog flags, and the whole symbol table of the
object is searched for TOKEN. Then the four oracle tables of TREE. Prints row, defined/undefined, symbol. A row that cannot be compiled is printed as NOT COMPILED, never as clean."""
import os,re,sys,subprocess,struct,concurrent.futures as cf
tok,T,pt,O=sys.argv[1:5]; os.makedirs(O,exist_ok=True); K={l.split()[0] for l in open(pt) if l.strip()}; R=T+'/rebuild/'
rd=lambda p: open(p,encoding='latin-1').read()
inc=re.compile(r'^\s*#\s*include\s*"([^"]+)"',re.M); memo={}
def reach(p,st=()):
    p=os.path.normpath(p)
    if p in memo: return memo[p]
    if p in st or not os.path.isfile(p): return False
    t=rd(p); r=tok in t
    if not r:
        for x in inc.findall(t):
            for b in (os.path.dirname(p),R+'include'):
                if os.path.isfile(b+'/'+x):
                    r=reach(b+'/'+x,st+(p,)); break
            if r: break
    memo[p]=r; return r
rows={}
for d,_,fs in os.walk(R+'src/compiled'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if m and m[1] not in K and reach(d+'/'+f): rows[m[1]]=d+'/'+f
cat=open(R+'build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); fl={}
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    }",cat,re.S):
    q=re.search(r"CompilerFlags = '([^']*)'",m[2]); fl[m[1]]=[x for x in (q[1] if q else '').split() if x not in('/O2','/Oy','/W3')]
print('rows outside the list that reach the word:',len(rows)); sys.stdout.flush()
def syms(p):
    d=open(p,'rb').read(); sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; out=[]
    while i<n:
        e=d[sp+18*i:sp+18*i+18]; nm=e[:8]
        if nm[:4]==b'\0\0\0\0': o=struct.unpack('<I',nm[4:])[0]; nm=d[st+o:d.index(b'\0',st+o)]
        out.append((nm.rstrip(b'\0').decode('latin-1'),struct.unpack_from('<h',e,12)[0])); i+=1+e[17]
    return out
env=dict(os.environ,FABLE_ROOT=T,FABLE_REPO=T)
def one(a):
    o=O+'/'+a+'.obj'
    if not os.path.isfile(o):
        try: subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',rows[a],o]+fl.get(a,[]),cwd=T,env=env,capture_output=True,timeout=170)
        except subprocess.TimeoutExpired: pass
    return a,(syms(o) if os.path.isfile(o) else None)
hit=set(); bad=0
with cf.ThreadPoolExecutor(int(os.environ.get('JOBS','1'))) as ex:
    for a,s in ex.map(one,sorted(rows)):
        if s is None: print(a,'NOT COMPILED'); bad+=1; continue
        for n,sec in s:
            if tok in n: print(a,'defines' if sec>0 else 'refers to',n); hit.add(a)
for t in ('self_symbols','reloc_bindings','descriptive_names','data_vas'):
    n=0
    for l in open(R+'oracles/'+t+'.tsv',encoding='utf-8',errors='replace'):
        if tok in l:
            ad=set(re.findall(r'\b0[0-9a-f]{7}\b',l.lower()))
            if not ad&K: print(t,l.rstrip()[:200])
            n+=1
    print(t,'lines with the word',n)
print('OLDSYM',tok,'rows compiled',len(rows)-bad,'not compiled',bad,'rows with the word in a symbol',len(hit),' '.join(sorted(hit)))
