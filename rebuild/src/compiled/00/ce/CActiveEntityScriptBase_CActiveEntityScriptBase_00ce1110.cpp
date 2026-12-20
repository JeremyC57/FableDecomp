// CActiveEntityScriptBase::CActiveEntityScriptBase(const CScriptThing&, unsigned __int64, unsigned long) -- spawned entity-script function bound to an entity
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CE1110, length 153 bytes (`ret 10h`).
// Callees: the entity's virtual slot 1 (+0x04, its name as a const CCharString&), the process root constructor
// (long, long, float) @ 0x00A44740 (called with 1, 0x40, 0.1f; the landed CLevelLoader 0x006C26B0 calls it
// too, its catalog label "CCreatureAction_CastBattleCharge" is propagated), CCharString::CCharString(const
// CCharString&) @ 0x0099EC30, CCharString::CCharString() @ 0x0099E4B0. Vtables: 0x012C2F9C (CSpawnedFuncBase)
// and 0x012C3594 (this class), no RTTI; 0x01238C8C = CScriptThing (rtti-vtables.tsv).
//
// Shape: the entity's name is fetched first (the argument of the inline CSpawnedFuncBase constructor, kept in
// ebx across the root constructor). CSpawnedFuncBase (PDB layout, 0x34 bytes): its vtable, ID = 1,
// LastScriptFrame = CurrentScriptFrame = -1 (`or eax,-1`), Name copied, AssociatedRegionName default-built,
// then FuncPaused/Interrupted and the PPredicate counted pointer zeroed from one `xor eax,eax` before the
// derived vtable store. This class (PDB layout, 0x58 bytes): PEntityScript zeroed, Flags, EntityUID (the
// 64-bit argument's two words) and Entity copy-constructed inline (only the CScriptThing vtable store
// survives; the counted pointer's info block is add-ref'd behind a null test).
// The CSpawnedFuncBase constructor must be `__forceinline` (a plain inline one is emitted out of line).
// Leaf: ??0CActiveEntityScriptBase@@QAE@ABVCScriptThing@@_KK@Z
// Home change (LF7, link-first, LF7_CTORHOME_1; rule 3, the unit / no-helper form): the body is the shared engine/CActiveEntityScriptBase.h
//   opt-in FABLE_RETAIL_CACTIVEENTITYSCRIPTBASE_CTOR_BODY (inline; the base constructor expanded through FABLE_RETAIL_CSPAWNEDFUNCBASE_CTOR_BODY,
//   the Entity copy through the existing FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY), the pick-any COMDAT that the ??_G row 0x00CE1200 also carries
//   (it constructs the class to emit the vtable): one definition, no LNK2005 against a strong home. Was a local model whose base call bound
//   the made-up ??0CScriptProcessBase@@QAE@JJM@Z; now ??0CSuspendableProcessMicrothread@@IAE@_NJM@Z (0x00A44740, still unresolved, as before).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_CTOR_BODY
#define FABLE_RETAIL_CACTIVEENTITYSCRIPTBASE_CTOR_BODY
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CActiveEntityScriptBase.h"

#pragma inline_depth(0)
namespace {   // Fidelity: scaffolding, not retail: one out-of-line call of the header's inline constructor (inlining off for this helper only), so this TU emits it as its COMDAT (the graded body); never called
CActiveEntityScriptBase* ConstructOne(const CScriptThing& entity, FableNScriptUInt64 uid, unsigned long flags) { return new CActiveEntityScriptBase(entity, uid, flags); }
}
