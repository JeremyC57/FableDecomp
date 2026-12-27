#!/usr/bin/env python3
"""fill_orphan.py verify N | fill W NW TOKEN : fills the orphan check's symbol cache with many rows a compiler start.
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
