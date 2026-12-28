import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p11 import *
CTI='''namespace NScript {
template<class P1,class P2> inline CPredicate_And<P1,P2>::CPredicate_And(const P1& first, const P2& second) : Predicate1(first), Predicate2(second) { }
}
'''
def src2(own,plan,ctor3='c'):
    # plan: list per round (2..): letters  d = end a lone alive, 2/3 = name the two/three-term table, D = end three-term, o = copy own, e = end own
    act={'d':'End(alive);','2':'new And2(alive, alive);','3':('new And3(two, alive);' if ctor3=='c' else 'MakeCopy(three);'),'o':'MakeCopy(own);','e':'End(own);','D':'End(two);'}
    s=H0%'#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n'+AL+(CTI if ctor3=='c' else '')+LT+'namespace NScript {\nnamespace {\ntypedef %s Own;\ntypedef %s And2;\ntypedef %s And3;\n'%(T(own),T(2),T(3))
    s+='template <class T> T* MakeCopy(const T& other) { return new T(other); }\ntemplate <class T> void End(T& predicate) { predicate.T::~T(); }\n'
    sig='CIsThingAlive& alive, And2& two, And3& three, Own& own'
    s+='template <int Round> class CStep { public: virtual void Next(%s); };\n'%sig
    n=len(plan)
    for i in range(n-1,-1,-1):
        s+='template <> inline void CStep<%d>::Next(%s) { %s%s }\n'%(i+2,sig,' '.join(act[c] for c in plan[i]),' new CStep<%d>;'%(i+3) if i<n-1 else '')
    s+='CPredicateBase* First(const CScriptThing& thing) { new CStep<2>; return new CIsThingAlive(thing); }\n}\n'
    return s+'void* Reference() { return (void*)&First; }\n}\n'
if __name__=='__main__':
    J=[]
    P={'A':['','d','3','oe'],'B':['','d3','','oe'],'C':['','d3','oe'],'E':['','d','2','3','','oe'],'F':['','dD','3','','oe'],'G':['','d','3','','oe']}
    for a,o in (('00ef6f40',3),('00ef6fe0',4),('00ef7060',5)):
        for k,p in P.items():
            for c in 'c':
                q=[x.replace('e','') if o==3 else x for x in p]
                J.append(('12_%s%s'%(k,c),a,src2(o,q,c),F0))
    rep(J)
