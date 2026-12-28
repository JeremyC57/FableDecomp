import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from r5 import *
ALL={'B':'CBanditWalker','C':'CCinemaMan','1':'CCrate1'}
def mk6(order,parts,early='',g=1):
    # early: entities whose factory is referenced in round 1; order: those referenced from the virtual one round later
    t=mk5(''.join(c for c in order+early),parts)
    i=t.index(K1); 
    s=(G if g else '')+''.join(KR[c] for c in early)
    s+='struct ZScript { virtual void Main(CinemaAllocator* a) { '+' '.join('a[%d] = &CinemaScript::%s::Alloc;'%(k,ALL[c]) for k,c in enumerate(order))+' } };\nZScript* MakeScript() { return new ZScript; }\n}\n'
    return t[:i]+s
if __name__=='__main__':
    J=[(o,p,e) for o,e in (('BC',''),('C',''),('1BC',''),('BC','1'),('C','1')) for p in ('D13','D2','DO13','13')]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1('r6_%s_%s_%s'%j,mk6(*j)),J): print(short(r).replace('VCIsThingAlive@NScript@@','A')[:520])
