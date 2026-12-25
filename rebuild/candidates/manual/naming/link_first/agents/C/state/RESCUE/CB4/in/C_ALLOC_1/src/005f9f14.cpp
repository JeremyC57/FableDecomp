// std::vector<CDefPointer<const CHeroAbilityDef> >::~vector() -- destroys the elements, then frees the block
// Leaf: ??1?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9F14, 35 bytes. Callers: 0x005F4B30, 0x005F64DD's group (0x005F66CD) and 0x0064DB2B.
// Callee: __destroy_aux<CDefPointer<const CHeroAbilityDef>*> 0x005F939F (__fastcall).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s", on)

template std::vector<CDefPointer<const CHeroAbilityDef> >::~vector();
