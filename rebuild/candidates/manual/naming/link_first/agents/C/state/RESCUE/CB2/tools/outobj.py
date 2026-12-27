"""outobj.py KIT ROW.. : the landed text of each row (outside the kit) compiled with HEAD's headers and with the draft headers r/KIT/inc before them -> r/KIT/oo/ROW.head.obj, ROW.new.obj (then wholeobj.py)"""
import sys,os,subprocess
from concurrent.futures import ThreadPoolExecutor as T
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/'+os.environ.get('TT','wt_cb2_h'); K=sys.argv[1]; rows=sys.argv[2:]; R=f'{S}/lanes/CB2/r/{K}'; D=R+'/oo'; os.makedirs(D,exist_ok=True)
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G)
def one(x):
    a,k=x; o=f'{D}/{a}.{k}.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I',C.CC,G+'/rebuild/src/compiled/'+C.ent[a]['Source'],o]+C.fl(a)+([f'-IZ:{R}/inc'] if k=='new' else []),capture_output=True,text=True,cwd=G,env=env,timeout=300)
    return a,k,os.path.exists(o),(r.stdout+r.stderr)[-300:]
with T(2) as p:
    bad=[q for q in p.map(one,[(a,k) for a in rows for k in('head','new')]) if not q[2]]
for q in bad: print('NO OBJECT',*q)
print('OUTOBJ',K,'rows',len(rows),'objects missing',len(bad))
