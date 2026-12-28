import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p5 import *
def T(n):
    t='CIsThingAlive'
    for i in range(n-1): t='CPredicate_And<%s, CIsThingAlive>'%t if i else 'CPredicate_And<CIsThingAlive, CIsThingAlive>'
    return t
def src(own,steps,end=1,three=1,d3=2):
    # steps: number of rounds before the own copy constructor is asked for; d3: round (counted from the front) in which the three-term table is named
    s=H0%'#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n'+AL+LT+'namespace NScript {\nnamespace {\ntypedef %s Own;\ntypedef %s And3;\n'%(T(own),T(3))
    s+='template <class T> T* MakeCopy(const T& other) { return new T(other); }\ntemplate <class T> void End(T& predicate) { predicate.T::~T(); }\n'
    last=steps
    s+='template <int Round> class CStep { public: virtual void Next(const And3& three, Own& own); };\n'
    s+='template <int Round> void CStep<Round>::Next(const And3& three, Own& own) { %snew CStep<Round + 1>; }\n'%('if (Round == %d) MakeCopy(three); '%d3 if three else '')
    s+='template <> inline void CStep<%d>::Next(const And3&, Own& own) { %sMakeCopy(own); }\n'%(last,'End(own); ' if end else '')
    s+='CPredicateBase* First(const CScriptThing& thing) { new CStep<2>; return new CIsThingAlive(thing); }\n}\n'
    s+='void* Reference() { return (void*)&First; }\n}\n'
    return s
if __name__=='__main__':
    J=[]
    for a,o in (('00ef6f40',3),('00ef6fe0',4),('00ef7060',5)):
        for st in (3,4,5):
            for th in ((0,2),(1,2),(1,3)):
                if th[0] and th[1]>=st: continue
                J.append(('11_%d_t%d%d'%(st,th[0],th[1]),a,src(o,st,o>3,th[0],th[1]),F0))
    rep(J)
