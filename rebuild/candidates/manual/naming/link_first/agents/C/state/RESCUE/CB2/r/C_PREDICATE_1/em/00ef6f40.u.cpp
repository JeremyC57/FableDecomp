// NScript::CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the three-term script predicate: own vtable, the nested two-term
// predicate copied inline (its vtable, then its two CIsThingAlive terms), then the third term
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF6F40, length 85 bytes (+ int3 padding).
// Callee: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x3).
// Vtables (script module, no RTTI): 0x012F6628 = this instantiation, 0x012E1B70 = the nested two-term predicate (its own copy
// constructor @ 0x00EF5C00 is expanded here), 0x012C32F0 = CIsThingAlive.
// Names: FableWin.pdb and Ego_d.pdb have this constructor and its vtable by these names.
// Layout: vptr, nested predicate +0x04 (vptr, CIsThingAlive +0x08 / +0x18), CIsThingAlive +0x28 (0x38 bytes).
// The deeper instantiations @ 0x00EF6FE0 / 0x00EF7060 call this copy (it is past the inliner's size budget).
// Inline-budget: inline_depth(0) round 1 -- it must call ~CIsThingAlive and the two-term destructor. Without it four copies differ:
//   0x00EF5B50 61 bytes for 33, 0x00E245A0 81 for 53, 0x00EF5B80 30 for 53, 0x00EF6D50 84 for 55. Own function 85 either way.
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

namespace {
// The rounds below are scaffolding and never called. The three implicit copy constructors exist only where something copies
// the class, and VC7.1 writes the other members of the predicates (pick-any copies) by the state it has them in: a destructor that
// is compiled already is taken with its full size, one that is not is expanded from its text. The compiler works in rounds: the
// virtual functions of a class table that one round names are compiled in the next.
//   StartRounds : names the table of CIsThingAlive by its constructor and does not end one.
//   round 1     : calls the destructors of the first two classes, and names the table of the three-term predicate.
//   round 2     : copies the class of this row.
template <class T> T* MakeCopy(const T& other) { return new T(other); }

template <int Round> class CCompileRound {
public:
    virtual void Next(CIsThingAlive& alive, CPredicate_And2& two,
                      CPredicate_And3& three);
};

template <> inline void CCompileRound<2>::Next(CIsThingAlive& alive, CPredicate_And2& two,
                                             CPredicate_And3& three)
{
    MakeCopy(three);
}

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template <> inline void CCompileRound<1>::Next(CIsThingAlive& alive, CPredicate_And2& two,
                                             CPredicate_And3& three)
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
