// std::vector<CEnvironmentThemeDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00473023, 35 bytes, thiscall; size TU
// Identity: called by operator= 0x00472EDA and _M_insert_overflow 0x00477169 of this vector only. Twin: the landed ~vector 0x0045359E, whose headers this row takes.
// Callees: __destroy_aux<CEnvironmentThemeDef*> 0x00450B1B, free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemeDef.h"
#pragma optimize("s", on)
template void std::vector<CEnvironmentThemeDef>::_M_clear();
