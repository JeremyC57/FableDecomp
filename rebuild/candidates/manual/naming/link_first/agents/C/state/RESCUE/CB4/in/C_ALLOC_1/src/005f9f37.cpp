// std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear() -- destroys the elements, then frees the block
// Leaf: ?_M_clear@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9F37, 35 bytes. Callers: 0x005F9F5A, 0x005FA10A and 0x00604ACE's group (0x00604AD3).
// Callee: __destroy_aux<CDefPointer<const CHeroAbilityDef>*> 0x005F939F (__fastcall). The body equals the destructor 0x005F9F14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s", on)

template void std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear();
