// std::vector<CScreenFilterSThingByPass>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD3D0B, 35 bytes, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x00CD3DCD of this vector; its byte twin 0x00CD3C8B is ~vector, whose headers this row takes.
// Callees: __destroy_aux<CScreenFilterSThingByPass*> 0x00CD3625, free 0x00BFEA14.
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
