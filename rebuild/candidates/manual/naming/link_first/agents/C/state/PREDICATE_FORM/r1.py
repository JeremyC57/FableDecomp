import os,sys,glob,subprocess,re; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
import pr
from pr import *
C=open(glob.glob(W+'/rebuild/src/compiled/00/ef/*00ef5ff0.cpp')[0]).read()
B='#define FABLE_RETAIL_BANDITWALKER_FACTORY_PASS31\n#define FABLE_RETAIL_BANDITWALKER_MAIN_PASS31\n#define FABLE_RETAIL_SCRIPT_MOVE_ENUM\n#define FABLE_RETAIL_C3DVECTOR\n'
G='NScript::CPredicateBase* CloneAlive(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }\n'
BW='CinemaAllocator GetBanditWalkerAllocator() { return &CinemaScript::CBanditWalker::Alloc; }\n'
CM='CinemaAllocator GetCinemaManAllocator() { return &CinemaScript::CCinemaMan::Alloc; }\n'
def mk(order,after=''):
    t=C.replace('#include "fable_string.h"\n',B+'#include "fable_string.h"\n',1)
    assert CM in t
    return t.replace(CM,''.join({'G':G,'B':BW,'C':CM}[c] for c in order))+after
def run1(n,t,fl=F0):
    d=S+'/tmp1/pr/'+n; os.makedirs(d,exist_ok=True); open(d+'/x.cpp','w').write(t); o=d+'/00ef5ff0.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',d+'/x.cpp',o]+fl,capture_output=True,text=True)
    if not os.path.exists(o): return n+' ERR '+(r.stdout+r.stderr)[-600:]
    h=subprocess.run(['python3',L+'/t/homes.py',o],capture_output=True,text=True).stdout
    s=''
    for a in ('00ef5ff0','00ef5840','00ef54a0','00ef6f40','00ef6fe0','00ef7060'):
        f=glob.glob(W+'/rebuild/src/compiled/00/ef/*%s.cpp'%a); own=re.search(r'^// Leaf: (\S+)',(SRC[a] if a in SRC else open(f[0]).read()),re.M).group(1)
        s+=a[4:]+subprocess.run(['python3','-c',"import cmpx;print(cmpx.cmpr(%r,%r,%r))"%(a,o,own)],cwd=L+'/t',capture_output=True,text=True).stdout.strip()+' '
    return n+' '+s+'| '+' ; '.join('%s %s'%(x.replace('?$CPredicate_And@','&')[:60],y) for x,y in re.findall(r'DIFFERS (\S+).*?(\d+)\)\)\]',h))
if __name__=='__main__':
    J=[(x or 'r_','r1_'+x) for x in ('C','BC','CB','GBC','GC','BCG','BGC','GCB')]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1(j[1],mk(j[0])),J): print(r)
