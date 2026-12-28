# cin.py : the three rows out of the real CCinemaMan::Main (0x00EF5FF0, six terms), with the real neighbours of register_scripts.cpp
from obj import *
import obj
f=[x for x in subprocess.run(['git','ls-files','rebuild/src/compiled/00/ef'],capture_output=True,text=True).stdout.split() if x.endswith('_00ef5ff0.cpp')][0]
T=''.join(l for l in open(f) if not re.match(r'// ',l))
def one(t,x,y):
    assert t.count(x)==1,(t.count(x),x[:70]); return t.replace(x,y)
CT='template <class P1, class P2> inline CPredicate_And<P1, P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }\n'
CL='template <class P1, class P2> inline CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And<P1, P2>(*this); }\n'
CA='inline CPredicateBase* CIsThingAlive::Clone() const { return new CIsThingAlive(Thing); }\n'
DA='inline CIsThingAlive::~CIsThingAlive() { }\n'
REFW='CinemaAllocator GetBanditWalkerAllocator() { return &CinemaScript::CBanditWalker::Alloc; }\n'
def cin(ct=1,cl=0,ca=0,da=0,td=0,walker=0,order_='wc'):
    t=T; q='namespace NScript {\n'+(CT if ct else '')+(CL if cl else '')+(CA if ca else '')+(DA if da else '')+'}\n'+(TB if td else '')
    t=one(t,'#define FABLE_RETAIL_PHASE1_ARCHER_PASS26\n',q+'#define FABLE_RETAIL_PHASE1_ARCHER_PASS26\n')
    if walker:
        t=one(t,'#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31\n','#define FABLE_RETAIL_SCRIPT_MOVE_ENUM\n#include "engine/EScriptEntityMoveType.h"\n#define FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31\n#define FABLE_RETAIL_BANDITWALKER_MAIN_PASS31\n#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31\n')
        g='CinemaAllocator GetCinemaManAllocator()'; i=t.index(g); j=t.index('\n',i)+1
        t=t[:i]+REFW+t[i:] if order_=='wc' else t[:j]+REFW+t[j:]
    return t
def crun(j):
    n,t,fl=j; d=O+'cin_'+n; os.makedirs(d,exist_ok=True); open(d+'/x.cpp','w').write(t); o=d+'/x.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',d+'/x.cpp',o]+fl,cwd=W,capture_output=True,text=True)
    return n,obj.show(o) if os.path.exists(o) else 'ERR '+(r.stdout+r.stderr)[-400:].replace('\n',' ')
def crep(J):
    with cf.ThreadPoolExecutor(3) as ex:
        for n,r in ex.map(crun,J): print('%-14s %s'%(n,r.replace('??_GCPredicateBase@NSc=31 ','')[:560]),flush=True)
if __name__=='__main__':
    crep([(n,cin(**k),F0) for n,k in {'w':dict(walker=1),'w_noct':dict(walker=1,ct=0),'w_da':dict(walker=1,da=1),'w_cl':dict(walker=1,cl=1),'w_cl_ca':dict(walker=1,cl=1,ca=1),'cw':dict(walker=1,order_='cw'),'cl':dict(cl=1)}.items()])
