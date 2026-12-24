# cc1.py OUTDIR ADDR...: compile landed rows of the worktree with catalog flags
import sys,os,subprocess
sys.path.insert(0,os.environ['N']); import census_pairs as CP
from concurrent.futures import ThreadPoolExecutor
ent=CP.catalog('.'); o=sys.argv[1]; os.makedirs(o,exist_ok=True)
def f(a):
    k=ent[a]; fl=[x for x in k.get('CompilerFlags','').split() if x not in ('/O2','/Oy','/W3')]
    r=subprocess.run(['nice','-n','10','python3','-I',os.environ['LT']+'/c32x/fx/cc.py','rebuild/src/compiled/'+k['Source'],f'{o}/{a}.obj']+fl,capture_output=True,text=True)
    ok=r.returncode==0 and os.path.exists(f'{o}/{a}.obj')
    if not ok: print(a,'FAIL',r.stdout[-300:],r.stderr[-200:])
    return ok
with ThreadPoolExecutor(int(os.environ.get('J','2'))) as e: r=list(e.map(f,sys.argv[2:]))
print(sum(r),'of',len(r),'compiled')
