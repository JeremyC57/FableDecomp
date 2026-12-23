"""heads.py SECONDS : compiles the landed source of every unheld row that my spellings touch (homes, users, other binders of a changed home) -> obj/<addr>.obj; resumes."""
import sys,time,pickle; sys.path.insert(0,'.')
from base import *; import coffu
def rows():
    callers=pickle.load(open(ME+'/data/callers.pkl','rb'))[0]; D={r['addr']:r for r in tsv(ME+'/data/decide.tsv')}; R=set()
    for x in tsv(ME+'/data/an1.tsv'):
        R|=set(x['users'].split(',')); 
        if D[x['addr']]['side']!='USE': R|={x['addr']}|set(callers.get(x['addr'],{}))
    R|={'00a6b1a0','00a6e5e0','00a7d570','00a7d610','00a7efe0','00a7f060'}
    return sorted(a for a in R if a in ent and not claim(a))
if __name__=='__main__':
    os.makedirs(ME+'/obj',exist_ok=True); T0=time.time(); R=rows(); n=0; bad=set(open(ME+'/data/head_bad.txt').read().split()) if os.path.exists(ME+'/data/head_bad.txt') else set()
    todo=[a for a in R if a not in bad and not os.path.exists(ME+'/obj/%s.obj'%a)]
    for a in todo:
        if time.time()-T0>float(sys.argv[1]): break
        ok,m=coffu.cc(path(ent[a]['Source']),ME+'/obj/%s.obj'%a,coffu.flags_of(ent[a]),toolset=ent[a].get('Compiler','')); n+=1
        if not ok: open(ME+'/data/head_bad.txt','a').write(a+'\n'); print('BAD',a,m[-200:])
    print(len(R),'rows',len(todo)-n,'left')
