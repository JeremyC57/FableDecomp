// CSpawnedFuncBase::CSpawnedFuncBase(const CCharString& name, unsigned long id) -- build a spawned script function: a 0x40-word, 0.1-timeslice running process with the given name and ID, no frames run, no region, no predicate
// Leaf: ??0CSpawnedFuncBase@@QAE@ABVCCharString@@K@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDD450, 80 bytes, `__fastcall`, `ret 8`; vtable 0x012C2F9C. The manifest label
//   (CSpawnedFunc<NScript::CExpression_FollowScript> ctor) is propagated: the body stores only the base vtable and takes two
//   arguments, and the landed CAT_BanditContact::Init 0x00E6AAC0 names 0x00CDD450 the CSpawnedFuncBase ctor (the CSpawnedFunc<T>
//   ctors such as 0x00E95F10 inline it).
// Callees: the process base ctor (bool running, long stackSize, float timeslice) 0x00A44740 (called with 1, 0x40, 0.1f),
//   CCharString(const CCharString&) 0x0099EC30, CCharString() 0x0099E4B0.
// Layout: Ego_r.pdb CSpawnedFuncBase 0x34 (ID +0x14, LastScriptFrame +0x18, CurrentScriptFrame +0x1C, Name +0x20,
//   AssociatedRegionName +0x24, FuncPaused +0x28, Interrupted +0x29, PPredicate +0x2C). Local polymorphic model: the generated
//   engine/CSpawnedFuncBase.h flattens the vptr into a data member, so it cannot carry the vtable store or the base ctor call.
// Shape: member-initialiser order (ID, both frames -1, Name copy, AssociatedRegionName default, the two bools, the counted
//   pointer's inline zeroing ctor); no /EHsc (retail has no EH frame).
// Home change (LF7, link-first, LF7_CTORHOME_1; rule 3, the unit / no-helper form): the body is the shared engine/CSpawnedFuncBase.h
//   opt-in FABLE_RETAIL_CSPAWNEDFUNCBASE_CTOR_BODY (inline), the pick-any COMDAT (selection 2) that 0x00CE1110 and 0x00CE1200, which
//   expand the constructor, also carry: one definition, no LNK2005 against a strong home. Was a local polymorphic model (CScriptProcessBase,
//   whose ctor bound the made-up ??0CScriptProcessBase@@QAE@JJM@Z); now the shared headers, so the 0x00A44740 call binds the PDB spelling
//   ??0CSuspendableProcessMicrothread@@IAE@_NJM@Z (still unresolved: nothing defines 0x00A44740 yet, as before).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_CTOR_BODY
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"

#pragma inline_depth(0)
namespace {   // Fidelity: scaffolding, not retail: one out-of-line call of the header's inline constructor (inlining off for this helper only), so this TU emits it as its COMDAT (the graded body); never called
CSpawnedFuncBase* ConstructOne(const CCharString& name, unsigned long id) { return new CSpawnedFuncBase(name, id); }
}
