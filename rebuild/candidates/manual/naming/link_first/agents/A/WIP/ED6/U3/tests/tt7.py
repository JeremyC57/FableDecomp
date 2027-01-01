"""[NOREF=1: link with /OPT:NOREF and print the output] tt7.py STAGE [ROWS..] : the tests of the rows as verify_and_land.behaviour_of runs them (alone, else with the row's object of STAGE/on), tests of STAGE first; STAGE/tests.tsv"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import shutil,contextlib,io
from pathlib import Path
st=os.path.abspath(sys.argv[1]); rows=sys.argv[2:] or open(st+'/rows').read().split(); os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]
if os.path.isdir(st+'/rebuild/include'): os.environ['FABLE_HDR_OVERLAY']=st+'/rebuild/include'
sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
wk=Path(st+'/tw%d'%os.getpid()); wk.mkdir(parents=True,exist_ok=True); rt=V.run_tool; log=[]
NR=os.environ.get('NOREF'); sr=V.subprocess.run
def sp(a,**k):
    r=sr(a,**k)
    if str(a[-1]).endswith('.exe'): print('   ',(r.stdout or '').strip()[-300:])
    return r
class SP: run=staticmethod(sp); __getattr__=lambda s,n: getattr(subprocess,n)
if NR: V.subprocess=SP()
def run(x,a,e):
    s=str(x).lower(); r=rt(x,['/OPT:NOREF']+a if NR and 'link.exe' in s else a,e)
    if 'link' in s: log.append((r.returncode,[y for y in r.stdout.splitlines() if 'error' in y]))
    elif r.returncode: print('\n'.join(y[-260:] for y in (r.stdout or '').splitlines() if 'error' in y)[:1500])
    return r
V.run_tool=run; o=open(st+'/tests.tsv','a' if sys.argv[2:] else 'w'); cnt=collections.Counter(); ss=st+'/rebuild/src/compiled/'
for a in rows:
    t=C()[a]['TestSource']; p=st+'/rebuild/tests/'+t; p=p if os.path.exists(p) else W+'rebuild/tests/'+t; s=ss+C()[a]['Source']; s=s if os.path.exists(s) else W+'rebuild/src/compiled/'+C()[a]['Source']
    (wk/(a+'.cpp')).write_text(V.vc71(open(s,encoding='utf-8',errors='replace').read()),encoding='utf-8'); log.clear(); ob=st+'/on/%s.obj'%a; ob=ob if os.path.exists(ob) else S+'/lanes/LK2/lp5/obj/%s.obj'%a
    V.use_toolset(C()[a].get('Compiler','')); v=V.behaviour_of(open(p,encoding='utf-8',errors='replace').read(),a,C()[a]['PassPattern'],wk,V.env(),ob); k=v+(' alone' if len(log)==1 else ' with object' if log else ''); cnt[k]+=1; o.write(a+'\t'+k+'\n')
    if not v=='PASS' or sys.argv[2:]: print(a,k,*(log[-1][1][:6] if log and v=='LINK_FAIL' else []),sep='\n   ')
shutil.rmtree(wk); print(len(rows),dict(cnt))
