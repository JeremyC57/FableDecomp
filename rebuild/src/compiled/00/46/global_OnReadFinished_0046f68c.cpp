// std::vector<CLensFlareElementDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCLensFlareElementDef@@V?$allocator@VCLensFlareElementDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046F68C, 35 bytes, thiscall; size TU
// Identity: called by the landed operator= 0x0046F565 and _M_insert_overflow 0x00476CBB of this vector (CSkyDef). Form of the landed 0x0046EE0A.
// Callees: __destroy_aux<CLensFlareElementDef*> 0x00450A74, free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CLensFlareElementDef.h"
#pragma optimize("s", on)
template void std::vector<CLensFlareElementDef>::_M_clear();
