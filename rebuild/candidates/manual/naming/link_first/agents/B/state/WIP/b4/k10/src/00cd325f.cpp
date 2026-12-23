// std::vector<CScriptGameResourceObjectScriptedThingBase>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD325F, 35 bytes, thiscall; size TU
// Identity: its only caller is the landed _M_insert_overflow 0x00CD36DF of this vector; its byte twin 0x00CD319B is ~vector, whose headers this row takes.
// Callees: __destroy_aux<CScriptGameResourceObjectScriptedThingBase*> 0x00CD2725, free 0x00BFEA14.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#pragma optimize("s", on)
template void std::vector<CScriptGameResourceObjectScriptedThingBase>::_M_clear();
