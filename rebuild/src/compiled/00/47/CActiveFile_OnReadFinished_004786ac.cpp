// std::vector<CAbilityTrackDef>::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@VCAbilityTrackDef@@V?$allocator@VCAbilityTrackDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004786AC, 35 bytes, thiscall; size TU
// Identity: called by operator= 0x0047857D and _M_insert_overflow 0x0047A5FF of this vector; its byte twin 0x00453406 is ~vector.
// Callees: __destroy_aux<CAbilityTrackDef*> 0x00450ACE, free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CAbilityTrackDef.h"
#pragma optimize("s", on)
template void std::vector<CAbilityTrackDef>::_M_clear();
