#ifndef FABLE_ENGINE_CISTHINGALIVE_H
#define FABLE_ENGINE_CISTHINGALIVE_H
// Retail model (hand-written 2026-10-29, wave 1 class-model migration): NScript::CIsThingAlive : CPredicateBase (Ego_r.pdb
// 0x10: Thing +0x04). No RTTI; vtable 0x012C32F0: 0 operator() 0x00CDF120 (`jmp [eax+12Ch]` = Thing.IsAlive(), CScriptThing
// slot 75), 1 Clone 0x00CDF130, 2 scalar deleting dtor 0x00CDF160; ~CIsThingAlive 0x00E241B0. Names: Ego_r.pdb + FableWin.pdb
// ??RCIsThingAlive@NScript@@UBE_NXZ, ?Clone@CIsThingAlive@NScript@@UBEPAVCPredicateBase@2@XZ, ??1CIsThingAlive@NScript@@UAE@XZ;
// the ctor ??0CIsThingAlive@NScript@@QAE@ABVCScriptThing@@@Z is FableWin-only (retail expands it inline: a row that needs
// the inline body defines it out of class after the include).
// Contract: engine/CScriptThing.h needs CCountedPointer<T> defined before the include.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CIsThingAlive.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "engine/CPredicateBase.h"
#include "engine/CScriptThing.h"

namespace NScript {
class CIsThingAlive : public CPredicateBase {
public:
    CIsThingAlive(const CScriptThing&);
    virtual bool operator()() const;                                     // slot 0  0x00CDF120
    virtual CPredicateBase* Clone() const;                               // slot 1  0x00CDF130
    virtual ~CIsThingAlive();                                            // slot 2  0x00CDF160 (scalar deleting); 0x00E241B0
#ifdef FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
private: // Both complete original PDB types: Thing is private; see sol_cisthingalive_original_types.json.
#endif
    CScriptThing Thing;                                                  // +0x04
};
}
#ifdef FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31
namespace NScript {
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
}
#endif
#ifdef FABLE_RETAIL_CISTHINGALIVE_BANDIT_OWNERS_PASS27
namespace NScript {
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
#ifdef _MSC_VER
#pragma inline_depth(2)
#endif
// Inline-budget: the predicate scalar at 0x00CDF160 calls the member destructor.
FABLE_FORCEINLINE CIsThingAlive::~CIsThingAlive() {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif

inline bool CIsThingAlive::operator()() const
{
    return Thing.IsAlive();
}

inline CPredicateBase* CIsThingAlive::Clone() const
{
    return new CIsThingAlive(Thing);
}
}
#endif

#ifdef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
// Row 0x00DA71E0 GuardChatter: the predicate temporary is built inline; its destructor body (0x00E241B0) expands the CScriptThing
// member cleanup one level deep.
#include "fable_compiler.h"
namespace NScript {
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
}
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
// Inline-budget: the predicate destructor 0x00E241B0 expands its member's destructor one level.
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif
#ifdef FABLE_RETAIL_CISTHINGALIVE_DTOR_OWNER_P50
// Owner row 0x00E241B0: the header's empty inline destructor (the body the GuardChatter block and the other script includers emit
// as a pick-any COMDAT), member cleanup expanded one level.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
// Inline-budget: the predicate destructor 0x00E241B0 expands its member's destructor one level.
inline NScript::CIsThingAlive::~CIsThingAlive() {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif

#ifdef FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30
// Both script TUs expand the predicate cleanup at registration-generated Main.
inline NScript::CIsThingAlive::~CIsThingAlive() {}
#endif

FABLE_STATIC_ASSERT_AT(30, sizeof(NScript::CIsThingAlive) == 0x10);

#endif // FABLE_RETAIL_NSCRIPT
#ifdef FABLE_RETAIL_BATTLE_MINION_MEMBERS
// Inline-budget: the predicate temporary calls its thing copy during construction and its member destructor during cleanup.
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif

#ifdef FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
// Retail opt-in (B12A 2026-12-08, row 0x00EE3140 CTH_Whisper::Main): the predicate ctor is expanded but its CScriptThing copy
// is CALLED (0x004ABE90) while the same TU expands the by-value CScriptThing copy of SetIsPushableByHero(Me, false) (pair with
// FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY and FABLE_RETAIL_CPREDICATEBASE_NOVTABLE). Forceinline ctor, nested inlining off (inline_depth(0)).
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
FABLE_FORCEINLINE NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif

#ifdef FABLE_RETAIL_NECROPOLIS_GHOST_ALIVE_PREDICATE
// Row 0x00CFBDF0 CNecropolisGhost::Main (B12A 2026-12-08): the predicate temporary is built inline (vtable 0x012C32F0 store, the
// member copied by the out-of-line copy constructor 0x004ABE90, retail 0x00CFBDFE..0x00CFBE12) and destroyed inline (vtable store,
// then the member's ~CScriptThing called, 0x004AA840 at 0x00CFBE34), while the row's other CScriptThing cleanups expand. Plain inline
// ctor: FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY's forceinline depth-0 ctor (with a depth-0 dtor) grades worse here (2322v2317).
namespace NScript {
inline CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}
}
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
// Inline-budget: the predicate destructor expands, its member's destructor is called.
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif

#endif // FABLE_ENGINE_CISTHINGALIVE_H
