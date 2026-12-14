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
