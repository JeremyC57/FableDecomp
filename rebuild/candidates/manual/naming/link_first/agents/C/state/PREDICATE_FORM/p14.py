import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p11 import *
from p12 import CTI
def src3(own,plan):
    # letters: a b c f o = call the destructor of one, two, three, four terms, own; 3 = name the three-term table by its constructor; m = copy own
    E=lambda v,t:'%s.%s::~%s();'%(v,t,t)
    act={'a':E('alive','CIsThingAlive'),'b':E('two','And2'),'c':E('three','And3'),'f':E('four','And4'),'o':E('own','Own'),'3':'new And3(two, alive);','2':'new And2(alive, alive);','m':'MakeCopy(own);','M':'MakeCopy(three);','N':'MakeCopy(four);'}
    s=H0%'#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n'+AL+CTI+LT+'namespace NScript {\nnamespace {\ntypedef %s Own;\n'%T(own)+''.join('typedef %s And%d;\n'%(T(i),i) for i in (2,3,4))
    s+='template <class T> T* MakeCopy(const T& other) { return new T(other); }\n'
    sig='CIsThingAlive& alive, And2& two, And3& three, And4& four, Own& own'
    s+='template <int Round> class CStep { public: virtual void Next(%s); };\n'%sig; n=len(plan)
    for i in range(n-1,-1,-1):
        z=any(c in 'abcfo' for c in plan[i])
        s+=('#pragma inline_depth(0)\n' if z else '')+'template <> inline void CStep<%d>::Next(%s) { %s%s }\n'%(i+2,sig,' '.join(act[c] for c in plan[i]),' new CStep<%d>;'%(i+3) if i<n-1 else '')+('#pragma inline_depth()\n' if z else '')
    return s+'CPredicateBase* First(const CScriptThing& thing) { new CStep<2>; return new CIsThingAlive(thing); }\n}\nvoid* Reference() { return (void*)&First; }\n}\n'
if __name__=='__main__':
    J=[]
    P={'00ef6f40':(3,[['','ab3','','m'],['','a','b3','','m'],['','a','b','3','','m'],['','a','b','3','m']]),
       '00ef6fe0':(4,[['','ab3','','om'],['','a','b3','','om'],['','a','b','3','','om'],['','ab3','','com']]),
       '00ef7060':(5,[['','ab3','','om'],['','a','b','3','','com'],['','ab3','','cfom'],['','ab3','','cf','om']])}
    for a,(o,L_) in P.items():
        for p in L_: J.append(('14_'+'-'.join(x or '.' for x in p),a,src3(o,p),F0))
    rep(J)
