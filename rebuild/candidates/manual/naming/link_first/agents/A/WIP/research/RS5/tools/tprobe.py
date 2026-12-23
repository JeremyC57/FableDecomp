import ccrow,copies,subprocess
from treerows import *
T_=targets()
for a,(n,t,need,ev,e,c) in sorted(T_.items()):
    if n is None: print('no name',a,selfn[a][:40],e,ev[:90])
print(len(T_),'rows',sum(1 for x in T_.values() if x[0]),'with name', sum(1 for x in T_.values() if x[1] and x[0]),'with text')
def tu(items):
    need=set(); txt=[]
    for a,(n,t,nd,ev,e,c) in items: need|=nd; txt.append(t)
    inc,d=decls(need,True); d=[x for x in d if 'class CHeroLogBook ' not in x and x not in ('class C3DVector { public: long probe; };','class CRGBColour { public: long probe; };')]
    if any('CHeroLogBook' in t for t in txt): d.append('class CHeroLogBook { public: class CHeroLogBookEntry { public: enum ECategory { E_probe }; long p; }; };')
    for u in ('00999e50','009d8410'):
        if any(u in x for x in d):
            d=[x for x in d if u not in x]+['struct CUnprovenKey_%s { long k; }; inline bool operator<(const CUnprovenKey_%s& a,const CUnprovenKey_%s& b) { return a.k<b.k; } struct CUnprovenValue_%s { CUnprovenKey_%s k; }; struct CUnprovenKeyOfValue_%s { const CUnprovenKey_%s& operator()(const CUnprovenValue_%s& v) const { return v.k; } };'%((u,)*8)]
    return '#include "engine/C3DVector.h"\n#include "engine/CRGBColour.h"\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY\n#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n#include "fable_compiler.h"\n#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "stlport/fable_map.h"\n'+'\n'.join('#include "engine/%s.h"'%i for i in sorted(inc) if i!='fable_string')+'\n'+'\n'.join(d)+'\n'+'\n'.join(txt)+'\n'
its=[(a,v) for a,v in sorted(T_.items()) if v[0] and v[1] and '?clear@?$set@' not in v[0] and a not in HOT and not who(a).startswith('B:')]
lo,hi=int(sys.argv[1]),int(sys.argv[2]); r=collections.Counter()
grp=its[lo:hi]
try: o,err=ccrow.compile('004ac4e0',tu(grp),'treeprobe')
except subprocess.TimeoutExpired: o,err=None,['timeout']
if not o: print('FAILED',[x[-230:] for x in err])
else:
    copies._o['probe']=o
    for a,(n,t,nd,ev,e,c) in grp:
        v=copies.cmp('probe',n,int(a,16)); r[v[0].split(':')[0].split('@')[0]]+=1
        if v[0]!='equal': print(a,v[0][:150],n[:80])
    print(r)
