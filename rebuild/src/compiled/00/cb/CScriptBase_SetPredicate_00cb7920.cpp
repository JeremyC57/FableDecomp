// Retail: mov ecx,[ecx+0x2c]; jmp target  (tail call, __fastcall)
// void __fastcall f(void* self){ t(*(void**)((char*)self+0x2c)); }
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cb7920 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPredicate@CScriptBase@@QAEXABVCPredicateBase@NScript@@@Z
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

void CScriptBase::SetPredicate(const NScript::CPredicateBase& predicate)
{
    PActiveThread->SetPredicate(predicate);
}
