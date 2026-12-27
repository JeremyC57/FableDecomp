"""trim.py ADDR.. : takes away one define/include line after the other from e/ADDR.cpp and keeps the shorter text when every section of the object stays the same"""
import sys,os,subprocess,re
from concurrent.futures import ThreadPoolExecutor
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_h'; R=S+'/lanes/CB2/r/C_SCRIPTHANDLE_3'; rows=sys.argv[1:]
os.environ.update(W=G,HT=G); sys.argv=[sys.argv[0],R+'/cmp']; sys.path.insert(0,S+'/lanes/CB2/tools'); sys.dont_write_bytecode=True
import cmpcopies as C
env=dict(os.environ,FABLE_ROOT=G,W=G,FABLE_REPO=G); m=lambda v:(v[0],v[3],[q[0] for q in v[4]])
def obj(a,t):
    p=R+'/var/trim_%s.cpp'%a; o=p[:-4]+'.obj'; open(p,'w').write(t)
    if os.path.exists(o): os.remove(o)
    subprocess.run(['python3','-I',C.CC,p,o,'/O2','/Oy','/W3','-IZ:%s/inc'%R]+os.environ.get('X2','').split(),capture_output=True,cwd=G,env=env,timeout=300)
    return {k:m(v) for k,v in C.sect(o).items()} if os.path.exists(o) else None
def run(a):
    p=R+'/e/%s.cpp'%a; t=open(p).read(); b=obj(a,t); gone=[]
    for l in [x for x in t.splitlines(True) if re.match(r'#define |#include "(fable_compiler|engine/(CWideScreenM|CScriptGameResourceObjectMovieBase|ETextGroup|CScriptThing.h|CIsThingAlive|TRetVoid))',x)]:
        u=t.replace(l,'',1)
        if obj(a,u)==b: t=u; gone.append(l.split()[1])
    open(R+'/var/trim_%s.txt'%a,'w').write(t); return a,len(b),gone
with ThreadPoolExecutor(2) as ex:
    for r in ex.map(run,rows): print(*r,flush=True)
