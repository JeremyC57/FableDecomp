// std::vector<CScreenFilterSThingByPass>::_M_clear() -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ?_M_clear@?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3D0B.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CScreenFilterSThingByPass.h"
#pragma optimize("s", on)
template void std::vector<CScreenFilterSThingByPass>::_M_clear();
