// std::vector<CDefPointer<const CHeroAbilityDef> >::~vector() -- STLport 4.6: destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9F14, 35 bytes.
// Caller: CTCInventoryAbilities::GetPrioritisedAbilityDefs 0x005F4B30. Unit in size mode.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::vector<CDefPointer<const CHeroAbilityDef> >::~vector();
