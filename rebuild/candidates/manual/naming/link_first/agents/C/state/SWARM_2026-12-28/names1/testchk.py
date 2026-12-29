"""testchk.py ROWS.txt OBJDIR OUT.tsv [TESTTREE] : the tests of the rows with the new objects, exactly as verify_and_land.behaviour_of runs them (alone first, then with the row's object).
Column 2: PASS alone (test holds its own copy: nothing to respell, goes on MODEL_TESTS.tsv), PASS with object, or the failure (the test names an old spelling: respell it, link lines in column 3).
TESTTREE: folder with rebuild/tests/.. of the kit; without a file there HEAD's test is taken."""
from base import *
import glob,shutil,time
from pathlib import Path
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline')
import verify_and_land as V
rows=open(sys.argv[1]).read().split(); od=os.path.abspath(sys.argv[2]); tt=sys.argv[4]+'/' if len(sys.argv)>4 else ''
wk=Path(HERE+os.environ.get('NAMES1_T','t')+'/tw'); shutil.rmtree(wk,ignore_errors=True); wk.mkdir(parents=True); e=V.env(); log=[]
rt=V.run_tool
def run(x,a,e_):
    r=rt(x,a,e_)
    if 'link' in str(x).lower(): log.append((r.returncode,[y for y in r.stdout.splitlines() if 'error' in y]))
    return r
V.run_tool=run; o=open(sys.argv[3],'w'); c=collections.Counter()
for a in rows:
    p=W+'rebuild/tests/'+ent[a]['TestSource']
    if tt and os.path.exists(tt+'rebuild/tests/'+ent[a]['TestSource']): p=tt+'rebuild/tests/'+ent[a]['TestSource']
    log.clear(); v=V.behaviour_of(open(p,encoding='utf-8',errors='replace').read(),a,ent[a]['PassPattern'],wk,e,od+'/%s.obj'%a)
    k=v+(' alone' if len(log)==1 else ' with object' if log else ''); c[k]+=1; o.write('%s\t%s\t%s\n'%(a,k,' // '.join(q[-160:] for q in (log[-1][1] if log and v=='LINK_FAIL' else [])[:4]))); o.flush()
print(len(rows),dict(c))
