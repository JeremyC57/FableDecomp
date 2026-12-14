// Null-guarded virtual call: `if (p) p->Slot2(1);` __fastcall p=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f35a90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteData@?$CCountedPointer@$$CBVCPredicateBase@NScript@@@@SIXPAX@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CPredicateBase.h"

template void FABLE_FASTCALL CCountedPointer<const NScript::CPredicateBase>::DeleteData(void*);
