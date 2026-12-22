// std::vector<CAppearanceModifierScalingDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478469, 35 bytes, thiscall; size TU
// Identity: called by operator= 0x0047832D and _M_insert_overflow 0x0047A1E9 of this vector; its byte twin 0x004533E3 is ~vector.
// Callees: __destroy_aux<CAppearanceModifierScalingDef*> 0x00450AB2, free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#pragma optimize("s", on)
template void std::vector<CAppearanceModifierScalingDef>::_M_clear();
