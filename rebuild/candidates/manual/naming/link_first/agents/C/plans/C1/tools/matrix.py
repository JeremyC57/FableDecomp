"""matrix.py: which spelling of the late destructor bodies gives both retail homes (??1CIsThingAlive 84 B expanded, ??_G 45 B calling ~CScriptThing) and leaves the leaf calling."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
import io,contextlib
B='''#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "fable_compiler.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& t) : Thing(t) { }
void Use(const NScript::CPredicateBase&);
bool T();
void Leaf(const CScriptThing& me)
{
    Use(NScript::CIsThingAlive(me)); T();
    while (T()) { Use(NScript::CIsThingAlive(me)); if (T()) return; }
}
'''
H1=funcs(opath('00e241b0'))['??1CIsThingAlive@NScript@@UAE@XZ']; H2=funcs(opath('00cdf160'))['??_GCIsThingAlive@NScript@@UAEPAXI@Z']
def w(d,t): return t if d is None else '#pragma inline_depth(%d)\n%s#pragma inline_depth()\n'%(d,t)
V.use_toolset(''); os.environ.pop('FABLE_HDR_OVERLAY',None)
for th in('none','inline','force','after'):
  for kw in('inline','FABLE_FORCEINLINE'):
    for d in(None,0,1,2,3):
        a=w(d,kw+' NScript::CIsThingAlive::~CIsThingAlive() { }\n')
        t={'none':'','inline':TH,'force':'FABLE_FORCEINLINE'+TH[6:],'after':''}[th] if 0 else {'none':'','inline':'inline CScriptThing::~CScriptThing() { }\n','force':'FABLE_FORCEINLINE CScriptThing::~CScriptThing() { }\n','after':''}[th]
        s=B+(a+'inline CScriptThing::~CScriptThing() { }\n' if th=='after' else t+a)
        p=ME+'/tmp/mini/mx.cpp'; open(p,'w').write(s)
        r=V.cl(['/nologo','/c','/O2','/Oy','/W3','/Fo'+p[:-4]+'.obj',p],V.env())
        if r.returncode: print(th,kw,d,'FAIL',r.stdout[-200:]); continue
        f=funcs(p[:-4]+'.obj'); g=lambda m,h:'%s %s'%(f[m].n,verdict(f[m],h)) if m in f else '-'
        L=f['?Leaf@@YAXABVCScriptThing@@@Z']
        print('%-7s%-18s%-5s ??1 %-10s ??_G %-10s leaf %d calls %d'%(th,kw,d,g('??1CIsThingAlive@NScript@@UAE@XZ',H1),g('??_GCIsThingAlive@NScript@@UAEPAXI@Z',H2),L.n,sum(x[2].startswith('??1CIsThing') for x in L.rel)))
