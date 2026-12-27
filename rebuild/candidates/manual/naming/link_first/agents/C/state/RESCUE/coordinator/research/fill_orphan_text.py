#!/usr/bin/env python3
"""fill_orphan_text.py verify N | fill W NW [TOKEN|@FILE] : like fill_orphan.py, but a row counts as filled only when the entry of its PRESENT text exists; fills the orphan check's symbol cache with many rows a compiler start.
Same compiler, flags, defines, key and entry text as coordinator/kit/orphan_check.py (fullkey, read); only the number of sources a cl.exe start
differs. verify N: N rows that have an entry are compiled in batches and compared with it, nothing is written. fill: rows whose text names TOKEN
(namers.py, as the check itself picks them) and that have no entry, highest address first; rows with /Zi, thin rows and failed batches are left to the gate."""
import sys,os,re,hashlib,subprocess,random,shutil,time,tempfile
from concurrent.futures import ThreadPoolExecutor
sys.dont_write_bytecode=True
W=os.environ['FABLE_ROOT']; S=os.environ['S']; os.chdir(W)
LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools'
for p in (LT+'/coordinator/kit',LT+'/coordinator',W+'/tools/decomp_pipeline'): sys.path.insert(0,p)
from objeq_rename import coff
import namers as NM, verify_and_land as V
CACHE=S+'/orphan_cache'; STUB=S+'/stubinc_equiv'; INC=os.path.abspath('rebuild/include')
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
SRC=lambda a:'rebuild/src/compiled/'+ent[a]['Source']
def pptext(a):
    args=['cpp','-P','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',INC,'-I',STUB,'-idirafter',INC,SRC(a)]
    r=subprocess.run(args,capture_output=True,text=True,errors='replace')
    if r.returncode: return None          # a header without a stub yet: the gate makes the stub, not this script
    return ' '.join(r.stdout.split()).replace(os.path.abspath('.'),'TREE')
def key(a):
    t=pptext(a)
    if t is None: return None
    c=ent[a].get('Compiler','')
    return hashlib.sha1((t+'\n##FLAGS##\n'+ent[a].get('CompilerFlags','')+'\n'+SRC(a)+('\n##TOOLSET##'+c if c else '')).encode()).hexdigest()
def rt(exe,args,e,_t=900):
    cmd=([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    try: return subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd,124,'','timeout')
V.run_tool=rt
def group(a): return (ent[a].get('Compiler',''),tuple(f for f in ent[a].get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')))
def compile_batch(g,rows,out):
    V.use_toolset(g[0]); fl=V.BASE_FLAGS+list(g[1]); shutil.rmtree(out,ignore_errors=True); os.makedirs(out)
    r=V.cl(['/nologo','/c']+fl+V.row_defines(fl)+['/Fo'+out+'/']+[os.path.abspath(SRC(a)) for a in rows],V.env()); res={}
    if r.returncode: return res
    for a in rows:
        o=out+'/'+os.path.basename(SRC(a))[:-4]+'.obj'
        if not os.path.exists(o): continue
        _,ys=coff(o); d={y['name'] for y in ys.values() if y['sec']>0 and y['cls'] in (2,3)}; u={y['name'] for y in ys.values() if y['sec']==0 and y['cls']==2}
        res[a]=''.join(f'D\t{n}\n' for n in sorted(d))+''.join(f'U\t{n}\n' for n in sorted(u))
    shutil.rmtree(out,ignore_errors=True); return res
def batches(rows,n=40):
    cur={}; seen={}
    for a in rows:
        g=group(a); b=os.path.basename(SRC(a)).lower()
        if any(f.startswith(('/Z','/Fd')) for f in g[1]) or b in seen.setdefault(g,set()): continue
        cur.setdefault(g,[]).append(a); seen[g].add(b)
        if len(cur[g])==n: yield g,cur.pop(g); seen[g]=set()
    for g,r in cur.items(): yield g,r
def fresh(rows): 
    with ThreadPoolExecutor(2) as ex: return dict(zip(rows,ex.map(key,rows)))
nz=lambda t: sorted(re.sub(r'\?A0x[0-9a-f]{8}','?A0x',l) for l in t.splitlines())   # the hash of the tree's path; orphan_check.py's NA() drops it too
t0=time.time()
if sys.argv[1]=='verify':
    have=sorted({f[:8] for f in os.listdir(CACHE) if f.endswith('.tsv')}&set(ent)); random.seed(int(time.time())); smp=random.sample(have,min(len(have),int(sys.argv[2])))
    same=diff=nokey=nofile=0; bad=[]; fails=0
    for g,r in batches(sorted(smp)):
        k=fresh(r); res=compile_batch(g,r,f'{S}/tmp_batch/v{os.getpid()}'); fails+=not res
        for a in r:
            f=f'{CACHE}/{a}.{k[a]}.tsv'
            if k[a] is None: nokey+=1
            elif not os.path.exists(f) or a not in res: nofile+=1
            elif nz(open(f,encoding='utf-8').read())==nz(res[a]): same+=1
            else: diff+=1; bad.append(a)
    print(f'verify: {len(smp)} rows, same {same}, differ {diff}, no key {nokey}, entry of another text or not compiled {nofile}, failed batches {fails}, {time.time()-t0:.0f}s',bad[:10]); sys.exit(diff>0)
w,nw=int(sys.argv[2]),int(sys.argv[3]); bysrc={}
for x,kv in ent.items(): bysrc.setdefault('rebuild/src/compiled/'+kv.get('Source','-'),set()).add(x)
nm=NM.Namers(bysrc); A4=sys.argv[4] if len(sys.argv)>4 else ''   # a token, @FILE (a list of rows) or nothing (every row)
cand={x.strip() for x in open(A4[1:])}&set(ent) if A4.startswith('@') else nm(A4) if A4 else set(ent)
THIN=re.compile(r'\s*#\s*include\s*"\.\./src/compiled/([^"]+)"\s*$'); rows=[]
for a in cand:
    l=[x for x in open(SRC(a),encoding='utf-8',errors='replace').read().splitlines() if x.strip() and not x.lstrip().startswith('//')] if os.path.exists(SRC(a)) else []
    if not l or (len(l)==1 and THIN.match(l[0])): continue
    rows.append(a)
rows=sorted(rows,reverse=True); rows=[x for i,x in enumerate(rows) if (i//40)%nw==w]; have=set(os.listdir(CACHE)); K={}
with ThreadPoolExecutor(2) as ex:
    for x,k in zip(rows,ex.map(key,rows)): K[x]=k
nk=[x for x in rows if K[x] is None]; todo=[x for x in rows if K[x] and f'{x}.{K[x]}.tsv' not in have]
print(f'{time.time()-t0:.0f}s {len(rows)} rows read, {len(nk)} without a key, {len(todo)} to fill',flush=True); rows=todo
new=0; nb=0
mine=[rows[j:j+40] for j in range(0,len(rows),40)]
for chunk in mine:
    for g,r in batches(chunk):
        k=K; r=[a for a in r if k[a]]
        if not r: continue
        res=compile_batch(g,r,f'{S}/tmp_batch/t{w}_{os.getpid()}'); nb+=1
        for a,t in res.items():
            f=f'{CACHE}/{a}.{k[a]}.tsv'
            if os.path.exists(f): continue
            tmp=f'{f}.{os.getpid()}.tmp'; open(tmp,'w',encoding='utf-8').write(t); os.replace(tmp,f); new+=1
    if nb%10==0: print(f'{time.time()-t0:.0f}s {new} written, at {chunk[-1] if chunk else "-"}',flush=True)
print(f'DONE {time.time()-t0:.0f}s {new} written')
