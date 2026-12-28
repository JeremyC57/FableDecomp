"""batch.py ROWLIST OUTDIR WORKERS CHUNK : compiles the rows (HEAD text of $W, catalog flags and toolset) with several sources per cl start.
A chunk in which a row gives no object is done again row by row. Prints the rows without an object."""
import sys,os,re,collections,subprocess,time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
S=os.environ['S'];W=os.environ['W'];sys.path.insert(0,S+'/lanes/CB1/t');sys.path.insert(0,W+'/tools/decomp_pipeline');os.environ['FABLE_ROOT']=W
import lib,verify_and_land as V
c=lib.cat();A=[a for a in open(sys.argv[1]).read().split() if a in c];O=sys.argv[2];N=int(sys.argv[3]);K=int(sys.argv[4]);os.makedirs(O,exist_ok=True)
DROP={'/O2','/Oy','/W3','none','(none)'}
G=collections.defaultdict(list)
for a in A: G[(tuple(f for f in c[a].get('CompilerFlags','').split() if f not in DROP),c[a].get('Compiler',''))].append(a)
J=[(k,v[i:i+K]) for k,v in G.items() for i in range(0,len(v),K)]
bad=[]
def one(a):
    r=lib.cc(lib.src(a),O+'/%s.obj'%a,lib.flags(a))
    if r[0]: bad.append(a)
def job(j):
    (fl,ts),v=j
    if ts or len(v)==1:
        for a in v: one(a)
        return
    d=O+'/_%s'%v[0];os.makedirs(d,exist_ok=True);f=V.BASE_FLAGS+list(fl)
    cmd=([V.WINE] if V.WINE else [])+[str(V.CL) if hasattr(V,'CL') else 'cl']
    try: V.cl(['/nologo','/c']+f+V.row_defines(f)+['/Fo'+d+'/']+[W+'/'+lib.src(a) for a in v],E)
    except Exception as e: print('chunk',v[0],repr(e)[:120])
    for a in v:
        o=d+'/'+os.path.basename(c[a]['Source'])[:-4]+'.obj'
        if os.path.exists(o): os.replace(o,O+'/%s.obj'%a)
        else: one(a)
    for x in os.listdir(d): os.unlink(d+'/'+x)
    os.rmdir(d)
V.use_toolset('');E=V.env();t=time.time()
def run_tool(exe,args,e,_t=600):
    cmd=([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    try: return subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=_t)
    except subprocess.TimeoutExpired: return subprocess.CompletedProcess(cmd,124,'','TIMEOUT')
V.run_tool=run_tool
with ThreadPoolExecutor(N) as x: list(x.map(job,J))
print('rows',len(A),'chunks',len(J),'no object',len(bad),bad[:8],'seconds',round(time.time()-t))
