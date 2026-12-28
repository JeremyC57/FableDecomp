// NScript::CPredicate_And::CPredicate_And(const NScript::CIsThingAlive& predicate1, const NScript::CIsVariableFalse& predicate2) -- CPredicate_And<CIsThingAlive, CIsVariableFalse>: build a quest-script "thing is alive and variable is false" predicate by copying both halves
// Leaf: ??0?$CPredicate_And@VCIsThingAlive@NScript@@VCIsVariableFalse@2@@NScript@@QAE@ABVCIsThingAlive@1@ABVCIsVariableFalse@1@@Z
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E7E020, 55 bytes (+9 int3), `__fastcall`, `ret 8`, returns `this`.
// Identity: FableWin.pdb ??0?$CPredicate_And@VCIsThingAlive@NScript@@VCIsVariableFalse@2@@NScript@@QAE@ABVCIsThingAlive@1@
//   ABVCIsVariableFalse@1@@Z. The class's vtable 0x012EA430 (no RTTI) holds operator() 0x00E7DE30 (Predicate1() &&
//   Predicate2() through the members' vtables), Clone 0x00E7E060 (`new` 0x1c + the inline copy) and the scalar
//   deleting destructor 0x00E7DFE0; it sits after the quest strings "MK_INTRO_WASP1..3" / "CutsceneWasp", next to
//   CIsVariableFalse's vtable 0x012EA43C (operator() `!*Variable`, Clone, destructor). 4 callers (0x00E7C923, ...),
//   each building the two halves on the stack first. The manifest's "deque<pair<CCharString, long>>::begin" is
//   propagated.
// Layout (Ego_r.pdb): CPredicate_And<P1, P2> {vptr; P1 Predicate1 +4; P2 Predicate2 +4+sizeof(P1)}; CIsThingAlive
//   {vptr 0x012C32F0; CScriptThing Thing +4} (16 bytes); CIsVariableFalse {vptr; bool* Variable +4} (8 bytes);
//   CPredicateBase is the 4-byte polymorphic base (vtable 0x012C2FF4).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (out of line: vptr, +4, the add-ref'd
//   counted pointer at +8).
// Model: every class is the shared one; operator(), Clone and the two operand classes' members are declared only, their homes are rows of their own.
// Shape: both member copies are the implicit (inline) copy constructors: each stores its vptr; CIsThingAlive's
//   calls the CScriptThing copy, CIsVariableFalse's copies the pointer.
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPREDICATE_AND_INLINE_DTOR
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CIsVariableFalse.h"
#include "engine/CPredicate_And.h"

namespace NScript {
template <class P1, class P2> inline CPredicate_And<P1, P2>::CPredicate_And(const P1& predicate1, const P2& predicate2)
    : Predicate1(predicate1), Predicate2(predicate2) { }
template CPredicate_And<CIsThingAlive, CIsVariableFalse>::CPredicate_And(const CIsThingAlive&, const CIsVariableFalse&);
}
