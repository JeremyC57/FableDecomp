import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from r6 import *
def mk7(plan,parts):
    # plan: list per round 1..; letters B C 1 = factory referenced in that round; G in round 1
    every=''.join(c for c in ''.join(plan) if c in ALL)
    t=mk5(every,parts); i=t.index(K1)
    s=(G if 'G' in plan[0] else '')+''.join(KR[c] for c in plan[0] if c in ALL)
    n=len(plan)
    if n>1:
        s+='template<int R> struct ZR { virtual void N(CinemaAllocator* a); };\n'
        for k in range(n-1,0,-1):
            s+='template<> inline void ZR<%d>::N(CinemaAllocator* a) { %s %s }\n'%(k,' '.join('a[%d] = &CinemaScript::%s::Alloc;'%(j,ALL[c]) for j,c in enumerate(plan[k])),'new ZR<%d>;'%(k+1) if k<n-1 else '')
        s+='void* Start() { return new ZR<1>; }\n'
    return t[:i]+s+'}\n'
if __name__=='__main__':
    J=[(p,q) for p in (['G1','','C'],['G1','','','C'],['G1','','','','C'],['G1','','','BC'],['G1','','B','','C'],['G1','','','','BC']) for q in ('D13','D2','D3')]
    with cf.ThreadPoolExecutor(4) as e:
        for r in e.map(lambda j: run1('r7_%s_%s'%('-'.join(x or '.' for x in j[0]),j[1]),mk7(*j)),J): print(short(r).replace('VCIsThingAlive@NScript@@','A').replace('CPersonalScript_EmptyScript','E')[:520])
