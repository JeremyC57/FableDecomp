import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from r4 import *
def T_(n):
    t='NScript::CIsThingAlive'
    for i in range(n-1): t='NScript::CPredicate_And<%s, NScript::CIsThingAlive>'%t
    return t
K1='template <class T> T* CopyOf(const T& other) { return new T(other); }\n'
def kk(n): return 'NScript::CPredicateBase* Copy%d(const %s& predicate) { return CopyOf(predicate); }\n'%(n,T_(n))
KR=dict(G=G,B=BW,C=CM)
KR['1']='CinemaAllocator GetCrate1Allocator() { return &CinemaScript::CCrate1::Alloc; }\n'
for n in (3,4,5): KR['kml'[n-3]]=kk(n)
KR['2']=kk(2)
def mk5(order,parts):
    t=C
    if 'B' in order: t=t.replace('#include "fable_string.h"\n',B+'#include "fable_string.h"\n',1)
    if 'C' not in order: t=t.replace('#define FABLE_RETAIL_CINEMA_ORIGINAL_BODY_PASS31\n','').replace('#define FABLE_RETAIL_CINEMA_ORIGINAL_FACTORY_PASS31\n','')
    t=t.replace(INC,INC+''.join(P[c] for c in parts))
    a='// Fidelity: scaffolding, not retail. AUTH30'
    if '1' in order: t=t.replace(a,crate(1)+a)
    return t.replace(CM,K1+''.join(KR[c] for c in order))
if __name__=='__main__':
    J=[(o,p) for o in ('BCklm','GBCklm','GC1klm','1BCklm','G1k','G1km','G1kml','1kml','kml1','kml1G','G1Bkml') for p in ('','D','D1')]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1('r5_%s_%s'%j,mk5(*j)),J): print(short(r).replace('VCIsThingAlive@NScript@@','A')[:520])
