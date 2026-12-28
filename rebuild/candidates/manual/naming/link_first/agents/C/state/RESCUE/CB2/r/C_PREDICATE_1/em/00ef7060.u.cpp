// NScript::CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the five-term script predicate: own vtable, the nested four-term
// predicate copied inline (its vtable, the three-term predicate by a call @ 0x00EF6F40, its fourth term), then the fifth term
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF7060, length 78 bytes (+ int3 padding).
// Callees: the three-term copy constructor @ 0x00EF6F40, CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x2).
// Vtables (script module, no RTTI): 0x012F678C = this instantiation, 0x012F6780 = the nested four-term predicate (its copy
// @ 0x00EF6FE0 is expanded here), 0x012C32F0 = CIsThingAlive.
// Names: FableWin.pdb and Ego_d.pdb have this constructor and its vtable by these names.
// Layout: vptr, nested predicate +0x04 (0x4c bytes), CIsThingAlive +0x50 (0x60 bytes).
// Inline-budget: inline_depth(0) round both rounds -- they must call the destructors. Without it in round 1 seven copies differ, without
//   it in round 2 four: 0x00EF6D90 55 bytes for 70, 0x00EF6DE0 70 for 88, 0x00EF6E40 75 for 90, 0x00EF6EA0 90 for 30. Own function 78 either way.
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
#define FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CPredicate_And.h"

namespace NScript {
template <class P1, class P2>
inline CPredicate_And<P1, P2>::CPredicate_And(const P1& first, const P2& second)
    : Predicate1(first), Predicate2(second)
{
}

typedef CPredicate_And<CIsThingAlive, CIsThingAlive> CPredicate_And2;
typedef CPredicate_And<CPredicate_And2, CIsThingAlive> CPredicate_And3;
typedef CPredicate_And<CPredicate_And3, CIsThingAlive> CPredicate_And4;
typedef CPredicate_And<CPredicate_And4, CIsThingAlive> CPredicate_And5;

namespace {
// The rounds below are scaffolding and never called. The three implicit copy constructors exist only where something copies
// the class, and VC7.1 writes the other members of the predicates (pick-any copies) by the state it has them in: a destructor that
// is compiled already is taken with its full size, one that is not is expanded from its text. The compiler works in rounds: the
// virtual functions of a class table that one round names are compiled in the next.
//   StartRounds : names the table of CIsThingAlive by its constructor and does not end one.
//   round 1     : calls the destructors of the first two classes, and names the table of the three-term predicate.
//   round 2     : calls the destructors of the larger predicates, then copies them; the smaller ones first.
template <class T> T* MakeCopy(const T& other) { return new T(other); }

template <int Round> class CCompileRound {
public:
    virtual void Next(CIsThingAlive& alive, CPredicate_And2& two,
                      CPredicate_And3& three, CPredicate_And4& four, CPredicate_And5& five);
};

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template <> inline void CCompileRound<2>::Next(CIsThingAlive& alive, CPredicate_And2& two,
                                             CPredicate_And3& three, CPredicate_And4& four, CPredicate_And5& five)
{
    three.CPredicate_And3::~CPredicate_And3();
    four.CPredicate_And4::~CPredicate_And4();
    five.CPredicate_And5::~CPredicate_And5();
    MakeCopy(three);
    MakeCopy(four);
    MakeCopy(five);
}

template <> inline void CCompileRound<1>::Next(CIsThingAlive& alive, CPredicate_And2& two,
                                             CPredicate_And3& three, CPredicate_And4& four, CPredicate_And5& five)
{
    alive.CIsThingAlive::~CIsThingAlive();
    two.CPredicate_And2::~CPredicate_And2();
    new CPredicate_And3(two, alive);
    new CCompileRound<2>;
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif

CPredicateBase* StartRounds(const CScriptThing& thing)
{
    new CCompileRound<1>;
    return new CIsThingAlive(thing);
}
}
}
