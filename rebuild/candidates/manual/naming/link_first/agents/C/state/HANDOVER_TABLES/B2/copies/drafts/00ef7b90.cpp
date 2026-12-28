// NScript::CPredicate_And<CIsThingConscious,CIsThingAlive>::Clone() -- Clone the conjunction with independent predicate copies.
// Leaf: ?Clone@?$CPredicate_And@VCIsThingConscious@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ
// Identity: original NScript CPredicate_And and original CIsThingConscious/CIsThingAlive names in both PDB name sets; own aggregate vtable012f6818 contains evaluation/Clone/destructor slots0/1/2, embedded tables012c2fe8/012c32f0 identify separate operand types. Original CScriptThing(const CScriptThing&)004abe90.
// Layout: active CScriptThing header aliased for actual CBaseClass inheritance and real counted pointer. Direct original CPredicateBase interface order is operator()/Clone/dtor (no invented CBaseClass root); nested Predicate1+4,Predicate2+20, each Thing+4. PC conjunction size36.
#include <new>
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CCPPointerInfo;
#include "engine/CCountedPointer.h"

// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR   // the user-written destructor of the class: its deleting destructor 0x00EF7B10 stores the own table 0x012F6818
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CIsThingConscious.h"
#include "engine/CPredicate_And.h"
namespace NScript {
template <class P1, class P2> inline CPredicate_And<P1, P2>::CPredicate_And(const P1& p, const P2& q) : Predicate1(p), Predicate2(q) { }
template <class P1, class P2> CPredicateBase* CPredicate_And<P1, P2>::Clone() const { return new CPredicate_And(Predicate1, Predicate2); }
template CPredicateBase* CPredicate_And<CIsThingConscious, CIsThingAlive>::Clone() const;
}
#ifdef _MSC_VER
typedef char ExactSize[sizeof(NScript::CPredicate_And<NScript::CIsThingConscious,NScript::CIsThingAlive>)==36?1:-1];
#endif
