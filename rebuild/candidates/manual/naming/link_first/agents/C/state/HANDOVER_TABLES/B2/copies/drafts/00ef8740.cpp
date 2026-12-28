// NScript::CPredicate_And<CIsThingConscious,CIsThingConscious>::CPredicate_And() -- Copy both predicate operands.
// Leaf: ??0?$CPredicate_And@VCIsThingConscious@NScript@@V12@@NScript@@QAE@ABVCIsThingConscious@1@0@Z
// Identity: original NScript CPredicate_And and original CIsThingConscious/CIsThingConscious names in both PDB name sets; own aggregate vtable012f687c contains evaluation/Clone/destructor slots0/1/2, embedded tables012c2fe8/012c2fe8 identify separate operand types. Original CScriptThing(const CScriptThing&)004abe90.
// Layout: active CScriptThing header aliased for actual CBaseClass inheritance and real counted pointer. Direct original CPredicateBase interface order is operator()/Clone/dtor (no invented CBaseClass root); nested Predicate1+4,Predicate2+20, each Thing+4. PC conjunction size36.
#include <new>
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CCPPointerInfo;
#include "engine/CCountedPointer.h"

// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// NScript predicates: the retail models from the shared headers (CPredicateBase: operator() / Clone / ~ slots 0-2; CIsThingAlive, CIsThingConscious: CScriptThing Thing +0x04, 0x10).
#include "engine/CIsThingAlive.h"
#include "engine/CIsThingConscious.h"
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR   // the ??_G 0x00EF8700 stores its own vtable: the destructor is written, inline
#include "engine/CPredicate_And.h"
namespace NScript {
template <class P1, class P2> inline CPredicate_And<P1, P2>::CPredicate_And(const P1& p1, const P2& p2) : Predicate1(p1), Predicate2(p2) { }
template <class P1, class P2> inline bool CPredicate_And<P1, P2>::operator()() const { return Predicate1() && Predicate2(); }
template <class P1, class P2> inline CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And(Predicate1, Predicate2); }
}
template class NScript::CPredicate_And<NScript::CIsThingConscious,NScript::CIsThingConscious>;
#ifdef _MSC_VER
typedef char ExactSize[sizeof(NScript::CPredicate_And<NScript::CIsThingConscious,NScript::CIsThingConscious>)==36?1:-1];
#endif