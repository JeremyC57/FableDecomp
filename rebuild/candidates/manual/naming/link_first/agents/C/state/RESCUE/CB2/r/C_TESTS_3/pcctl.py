# controls of the pure call, operator new and operator delete tests: python3 pcctl.py et|t0 [ROW..]
import os,sys; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import tl,re
from concurrent.futures import ThreadPoolExecutor
D='extern "C" int __cdecl _purecall();\n'; H='#include "engine/CTCSwitchableNavigation.h"'
hdr=tl.head('rebuild/include/engine/CTCSwitchableNavigation.h'); a1='CTCSwitchableNavigation(CThing& thing):CTCBase(thing),MapIndex(0){}'; a2=' virtual ~CTCSwitchableNavigation(); '; assert hdr.count(a1)==1 and hdr.count(a2)==1
h1=D+hdr.replace(a1,a1[:-1]+' _purecall(); }'); h2=D+hdr.replace(a2,' virtual ~CTCSwitchableNavigation() { _purecall(); } ')
C={'004d483f':(H,h1),'004d486f':(H,h2),'007876d0':('CTCSwitchableNavigation::~CTCSwitchableNavigation()\n{\n',None),'00900241':(': NextHawkFrame(0)\n{\n',': NextHawkFrame(0)\n{\n    _purecall();\n'),
'009e99c0':('CMemoryFile::CMemoryFile(const CMemoryFile& other)\n{\n',None),'00f2d6e0':None,'0070e8b0':None,'00b94540':None}
PROTO=re.compile(r'(?m)^[^\s/#].*(?:::Main\(\)|::NPCAttitudeProcess\(.*\)|CScriptDef::Transfer\(.*\)|CAnimateThing::Update\(.*\)|CEngineSceneMap::ResizeLevels\(.*\))\s*\{')
def text(a):
    s=tl.head([f for f in tl.FL if f.endswith('_%s.cpp'%a)][0])
    for _ in range(3):
        m=re.search(r'#include "\.\./src/compiled/(\S+)"\n?',s)
        if not m: break
        s=s.replace(m[0],tl.head('rebuild/src/compiled/'+m[1]))
    return s
def one(a):
    t0=os.path.join(str(tl.X),W_,a+'.cpp'); s=text(a); c=C.get(a)
    call={'0070e8b0':'::operator delete(::operator new(4));','00b94540':os.environ.get('CALL94','::operator new(4);')}.get(a,'_purecall();')
    if c: old,new=c; new=new or old+'    '+call+'\n'
    else:
        m=PROTO.search(s)
        if not m: return a,'no place'
        old=m[0]; new=old+' '+call+'\n'
    if s.count(old)!=1: return a,'COUNT %d'%s.count(old)
    if '_purecall' in new and D not in new:   # the declaration goes in front of the first line of code
        i=s.index('\n#')+1; j=s.index('\n',i); first=s[i:j+1]; return a,tl.go2(a,t0,s[:i]+D+s[i:].replace(old,new,1),'p_'+W_)
    return a,tl.go2(a,t0,s.replace(old,new,1),'p_'+W_)
def go2(a,T,src,tag):
    h=tl.head; p=[f for f in tl.FL if f.endswith('_%s.cpp'%a)][0]; tl_h=lambda q: src if q==p else h(q)
    return tl.go_text(a,T,src,tag)
tl.go2=go2; W_=sys.argv[1]
with ThreadPoolExecutor(2) as P:
    for a,z in P.map(one,sys.argv[2:] or list(C)+'00de8370 00e54e90 00e72630 00e7c010 00e97070 00e9e420 00ece7f0'.split()): print(W_,a,str(z)[:330],flush=True)
