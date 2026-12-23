"""whohas.py KDIR x (KIT.tsv lines address, .., symbol; several symbols per address allowed): every landed row that defines one of the symbols after the kit, graded against retail with pk_all.py. Writes KDIR/WHO.tsv. Made from definers.py KDIR ADDR[,ADDR..] : for each home of the kit that turns pick-any (or, with ALL, for each self the kit changes), every landed row whose object defines the home's new name (orphan_cache: the symbol lists step 6b reads),
compiled from FullDecomp's text and compared with the kit's home by comdat_cmp.py. Writes KDIR/DEFINERS.tsv. A row of the kit is compiled from the kit's text."""
import sys,os,re,glob,subprocess,collections
K='/opt/fable_lane/p9_b6/'; kd=sys.argv[1]; H=sys.argv[2].split(',') if sys.argv[2]!='ALL' else [l.split('\t')[0] for l in open(kd+'/KIT.tsv').read().split('\n')[1:] if l.split('\t')[2:3]==['self']]+(open(kd+'/PICKANY.txt').read().split() if os.path.exists(kd+'/PICKANY.txt') else []); C='/opt/fable_lane/orphan_cache/'; W=K+'wt2'; LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools/'
src={os.path.basename(p)[:-4]:p for d in ('src','thin') for p in glob.glob(f'{kd}/{d}/*.cpp')}
def g3(p,a,tag):
    t=subprocess.run(['bash',K+'w2/v/g3.sh',p,a],capture_output=True,text=True).stdout; o=f'{K}try/def/{a}.{tag}.obj'; q=f'{K}try/g3_{a}/{a}.obj'
    if os.path.exists(q): os.replace(q,o); return o,t.split('\n')[0]
    return None,t.split('\n')[0]
os.makedirs(K+'try/def',exist_ok=True); sel={}
for l in open(kd+'/KIT.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>5 and q[2]=='self': sel[q[0]]=q[5]
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.split('\t'); sel.setdefault(q[0],q[1])
want={l.split('\t')[5]:l.split('\t')[0] for l in open(kd+'/KIT.tsv').read().split('\n')[1:] if l}
D=collections.defaultdict(set); n=set()
for f in os.listdir(C):
    if not f.endswith('.tsv'): continue
    n.add(f[:8])
    try: t=open(C+f,encoding='utf-8').read()
    except OSError: continue
    for s in want:
        if '\nD\t'+s+'\n' in '\n'+t: D[s].add(f[:8])
files={}
for p in subprocess.run(['git','-C',W,'ls-tree','-r','--name-only','HEAD','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if m: files[m[1]]=p
# rows without an index entry: every one whose source or include closure (all branches, so a superset) names all class / enum types of the symbol is compiled and read
INC=W+'/rebuild/include/'; memo={}
def closure(p,seen):
    if p in seen: return
    seen.add(p)
    if p not in memo:
        try: x=open(p,encoding='utf-8',errors='replace').read()
        except OSError: x=''
        L=[]
        for h in re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)',x,re.M):
            for q in (os.path.join(os.path.dirname(p),h),INC+h):
                if os.path.exists(q): L.append(os.path.normpath(q)); break
        memo[p]=(set(re.findall(r'\b[A-Z]\w{4,}',x)),L)
    for q in memo[p][1]: closure(q,seen)
GEN={'CVectorMap','CKeyPairCompareLess','CDefPointer','CPersistTraits','CIntelligentPointer'}
def types(s): m=re.match(r'\?(\w+)@((?:\w+@)+)@',s); M=set([m[1]]+m[2].split('@')) if m else set(); return {x for x in M if re.fullmatch(r'[A-Z]\w{4,}',x)}|{x for x in re.findall(r'(?:(?<!N)[VU]|W4|\?\?[01]|\?\?_[GE])(\w+?)@',s) if re.match(r'[A-Z][A-Za-z0-9]\w{3,}',x)}   # constructors and destructors name their class first
def syms(o): return {x.split()[-1] for x in subprocess.run(['llvm-nm','--defined-only',o],capture_output=True,text=True).stdout.split('\n') if x.strip()}
want={s:h for s,h in want.items() if not s.startswith('_$E')}   # static initializers and atexit destructors are local symbols
TY={s:types(s) for s in want}; TY={s:(v-GEN or v) for s,v in TY.items()}; extra=0; bad=[]; CNT={}
for s in TY:
    if not TY[s] and 'PAXU?$pair@QAXM' in s or not TY[s] and '$map@PAXM' in s: TY[s]={'CTCHaste'}   # map<void*, float>: engine/CTCHaste.h is the only header with it

import hashlib,json
_V=[]
def V():
    if not _V:
        r=subprocess.run(['bash','-c','source '+K+'env2; env -0'],capture_output=True,text=True).stdout; os.environ.update(dict(x.split('=',1) for x in r.split('\0') if '=' in x)); sys.path.insert(0,W+'/tools/decomp_pipeline')
        import verify_and_land as v; _V.append(v); ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read(); D={}
        for b in ps.split('[pscustomobject]@{')[1:]:
            g=lambda n:(re.search(r"\b%s = '([^']*)'"%n,b) or [0,''])[1]; D[g('Address')]=([f for f in g('CompilerFlags').split() if f not in v.BASE_FLAGS],g('Compiler'))
        _V.append(D)
    return _V
fh={}
def h1(p):
    if p not in fh: fh[p]=hashlib.sha1(open(p,'rb').read()).hexdigest()
    return fh[p]
def cached(a,seen):
    """symbols of the row's object at HEAD; kept in try/symc by the hash of the source, every file of its include closure, flags and toolset, so later kits do not compile it again"""
    v,D=V(); fl,ts=D.get(a,([],'')); k=hashlib.sha1(json.dumps([sorted(h1(p) for p in seen),fl,ts]).encode()).hexdigest(); c=f'{K}try/symc/{a}.{k[:16]}'
    if os.path.exists(c): return set(open(c).read().split('\n'))
    from pathlib import Path
    s=Path(f'{K}try/def/{a}.cpp'); s.write_bytes(open(W+'/'+files[a],'rb').read() if a not in dirty else subprocess.run(['git','-C',W,'show','HEAD:'+files[a]],capture_output=True).stdout)
    if os.path.dirname(files[a]).count('/') and re.search(rb'#\s*include\s*"\.\.?/',s.read_bytes()): s=Path(W+'/'+files[a])   # an Option S row includes its owner by a relative path
    o=Path(f'{K}try/def/{a}.def.obj'); o.unlink(missing_ok=True); v.use_toolset(ts); F=v.BASE_FLAGS+fl; v.cl(['/nologo','/c']+F+v.row_defines(F)+[f'/Fo{o}',str(s)],v.env()); v.use_toolset('')
    if not o.exists(): return None
    y=syms(str(o)); os.makedirs(K+'try/symc',exist_ok=True); open(c,'w').write('\n'.join(sorted(y))); 
    if not (set(want)&y): o.unlink()
    return y
dirty={re.search(r'_([0-9a-f]{8})\.cpp$',l)[1] for l in subprocess.run(['git','-C',W,'diff','--name-only','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if re.search(r'_([0-9a-f]{8})\.cpp$',l)}
LL={s for s in TY if not TY[s]}; assert all('V?$vector@U?$pair@JJ@std' in s for s in LL),LL   # no class name: only vector<vector<pair<long, long> > > is known; no header names it, so the row's own text is matched
for a in sorted(set(files)-n):
    if a in src: continue
    seen=set(); closure(os.path.normpath(W+'/'+files[a]),seen); tok=set().union(*(memo[p][0] for p in seen))
    w=[s for s in want if TY[s] and TY[s]<=tok]
    if LL and re.search(r'vector\s*<\s*(std::)?vector\s*<\s*(std::)?pair\s*<\s*long\s*,\s*long\b',open(W+'/'+files[a],encoding='utf-8',errors='replace').read()): w+=list(LL)
    if not w: continue
    if os.environ.get('DEFINERS_COUNT'): extra+=1; [CNT.__setitem__(want[s],CNT.get(want[s],0)+1) for s in w]; continue
    extra+=1; y=cached(a,seen)
    if y is None: bad.append(a); continue
    for s in w:
        if s in y: D[s].add(a)
if os.environ.get('DEFINERS_COUNT'): print('would compile',extra,sorted(CNT.items(),key=lambda x:-x[1])[:12]); sys.exit()
for r in src:
    o,g=g3(src[r],r,'kit'); y=syms(o) if o else set()
    for s in want:
        D[s].discard(r)
        if s in y: D[s].add(r)
    if not o: bad.append(r)
print('types per home',{want[s]:sorted(v) for s,v in TY.items()}); print('rows without an index entry that name them, compiled:',extra,'no object:',bad)
print('rows in the index',len(n),'landed',len(files),'landed without an index entry',len(set(files)-n))
nh=os.path.abspath(kd)+'/nh.tsv'; open(nh,'w').write(''.join(s+'\taddr:'+a+'\n' for s,a in want.items())); out=['home\trow\tin_kit\tverdict\tbytes\tretail\tsymbol']
rows=sorted({r for s in D for r in D[s] if r in files or r in src})
print("rows",len(rows),rows)
for r in rows:
    if r in src: p=src[r]
    else: p=f'{K}try/def/{r}.cpp'; open(p,'wb').write(subprocess.run(['git','-C',W,'show','HEAD:'+files[r]],capture_output=True).stdout)
    o,g=g3(p,r,'def'); lf=re.search(r'// Leaf: (\S+)',open(p,errors='replace').read())
    x=subprocess.run(['python3','-I','-B',LT+'pk_all/pk_all.py',o,r,'--leaf='+(lf[1] if lf else ''),'--tsv','--nohome='+nh],capture_output=True,text=True,cwd=W).stdout if o else ''
    for l in x.split('\n'):
        q=l.split('\t')
        if q[-1] in want: out.append('\t'.join((want[q[-1]],r,'kit' if r in src else 'landed',q[0]+' '+q[2],q[5],q[6],q[-1]))); print(out[-1][:150])
open(kd+'/WHO.tsv','w').write('\n'.join(out)+'\n')
