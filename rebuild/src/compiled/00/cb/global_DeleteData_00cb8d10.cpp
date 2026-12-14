//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00e93eb0/respell/00cb8d10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DeleteData@?$CCountedPointer@VCSpawnedFuncBase@@@@SIXPAX@Z
// Flags: /O2 /Oy /W3
// The counted thread at 00cb7e50 stores this typed deletion callback at +31.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CSpawnedFuncBase.h"
template void FABLE_FASTCALL CCountedPointer<CSpawnedFuncBase>::DeleteData(void*);
