// std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear() -- STLport 4.6 _vector.h: destroy the elements, then free the block
// Leaf: ?_M_clear@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9F37, 35 bytes, thiscall; size TU
// Identity: called by operator= 0x005F9F5A and _M_insert_overflow 0x005FA10A of this vector only. Twin: ~vector 0x005F9F14.
// Callees: __destroy_aux<CDefPointer<const CHeroAbilityDef>*> 0x005F939F, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
#pragma optimize("s", on)
template void std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear();
