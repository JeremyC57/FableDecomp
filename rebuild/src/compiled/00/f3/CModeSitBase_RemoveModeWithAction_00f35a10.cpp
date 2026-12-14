// CModeSitBase::SetPredicate  @ 0x00f35a10
// __fastcall void(CModeSitBase* this, CCreatureActionBase* action)
// this->field2c.Reset( action->GetActionId() )
// virtual slot 1 (vtable+4) returns a value; passed to a thiscall on this+0x2c.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   subobject at this+0x2c; Reset is thiscall @ 0x00f35aa0
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f35a10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPredicate@CSpawnedFuncBase@@QAEXABVCPredicateBase@NScript@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CPredicateBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"

void CSpawnedFuncBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    PPredicate.Reset(predicate.Clone());
}
