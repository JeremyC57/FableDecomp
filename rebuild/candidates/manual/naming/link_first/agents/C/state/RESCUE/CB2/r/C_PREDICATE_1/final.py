# final.py : the clean texts of the three rows -> e/ (old ones kept in e.b10) ; python3 final.py [write]
from rnd import *
NOTE='''// The rounds below are scaffolding and never called. The three implicit copy constructors exist only where something copies
// the class, and VC7.1 writes the other members of the predicates (pick-any copies) by the state it has them in: a destructor that
// is compiled already is taken with its full size, one that is not is expanded from its text. The compiler works in rounds: the
// virtual functions of a class table that one round names are compiled in the next.
//   StartRounds : names the table of CIsThingAlive by its constructor and does not end one.
//   round 1     : calls the destructors of the first two classes, and names the table of the three-term predicate.
//   round 2     : %s.
'''
R2={3:'copies the class of this row',4:'calls the destructors of the three- and the four-term predicate, then copies the four-term one',5:'calls the destructors of the larger predicates, then copies them; the smaller ones first'}
IB={'00ef6f40':['// Inline-budget: inline_depth(0) round 1 -- it must call ~CIsThingAlive and the two-term destructor. Without it four copies differ:',
 '//   0x00EF5B50 61 bytes for 33, 0x00E245A0 81 for 53, 0x00EF5B80 30 for 53, 0x00EF6D50 84 for 55. Own function 85 either way.'],
 '00ef6fe0':['// Inline-budget: inline_depth(0) round both rounds -- they must call the destructors. Without it in round 1 six copies differ, without'
 ,'//   it in round 2 two: 0x00EF6D90 55 bytes for 70, 0x00EF6E40 75 for 90. Own function 52 either way.'],
 '00ef7060':['// Inline-budget: inline_depth(0) round both rounds -- they must call the destructors. Without it in round 1 seven copies differ, without',
 '//   it in round 2 four: 0x00EF6D90 55 bytes for 70, 0x00EF6DE0 70 for 88, 0x00EF6E40 75 for 90, 0x00EF6EA0 90 for 30. Own function 78 either way.']}
def fin(a):
    k=K[a]; P=lambda n:'CPredicate_And%d'%n; V={2:'two',3:'three',4:'four',5:'five'}
    hd=''.join(l+'\n' for l in HEAD[a].splitlines() if not l.startswith(('// Scaffolding','// reference VC7.1')))
    t=hd+'\n'.join(IB[a])+'\nclass CCPPointerInfo;\n#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR\n#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31\n#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30\n#include "engine/CScriptThing.h"\n#include "engine/CIsThingAlive.h"\n#include "engine/CPredicate_And.h"\n\nnamespace NScript {\n'
    t+='template <class P1, class P2>\ninline CPredicate_And<P1, P2>::CPredicate_And(const P1& first, const P2& second)\n    : Predicate1(first), Predicate2(second)\n{\n}\n\n'
    t+='typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;\n'+''.join('typedef CPredicate_And<%s, CIsThingAlive> %s;\n'%(P(n-1),P(n)) for n in range(3,k+1))
    t+='\nnamespace {\n'+NOTE%R2[k]+'template <class T> T* MakeCopy(const T& other) { return new T(other); }\n\n'
    lines=['CIsThingAlive& alive, CPredicate_And2& two']+([', '.join(P(n)+'& '+V[n] for n in range(3,k+1))])
    def sig(ind): return lines[0]+',\n'+ind+lines[1]
    t+='template <int Round> class CCompileRound {\npublic:\n    virtual void Next(%s);\n};\n\n'%sig(' '*22)
    e=lambda v,c:'    %s.%s::~%s();\n'%(v,c,c)
    r2=''.join(e(V[n],P(n)) for n in range(3,k+1) if k>3)+''.join('    MakeCopy(%s);\n'%V[n] for n in (range(3,k+1) if k==5 else [k]))
    r1=e('alive','CIsThingAlive')+e('two',P(2))+'    new CPredicate_And3(two, alive);\n    new CCompileRound<2>;\n'
    f=lambda i,b:'template <> inline void CCompileRound<%d>::Next(%s)\n{\n%s}\n'%(i,sig(' '*45),b)
    on='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; off='#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
    t+=(on+f(2,r2)+'\n'+f(1,r1)+off) if k>3 else f(2,r2)+'\n'+on+f(1,r1)+off
    t+='\nCPredicateBase* StartRounds(const CScriptThing& thing)\n{\n    new CCompileRound<1>;\n    return new CIsThingAlive(thing);\n}\n}\n}\n'
    return t
if __name__=='__main__':
    rep([('fin',a,fin(a),F0) for a in A])
    if len(sys.argv)>1:
        os.makedirs(R+'e.b10',exist_ok=True)
        for a in A:
            if not os.path.exists(R+'e.b10/%s.cpp'%a): open(R+'e.b10/%s.cpp'%a,'w').write(open(R+'e/%s.cpp'%a).read())
            open(R+'e/%s.cpp'%a,'w').write(fin(a))
