// std::vector<CQuickAccessItemButtonGuiDef>::~vector() -- destroy the elements, free the block
// Leaf: ??1?$vector@VCQuickAccessItemButtonGuiDef@@V?$allocator@VCQuickAccessItemButtonGuiDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004532C3.
// Identity: called twice by ~CPlayerGuiDef 0x00459E46 for the vector members QuickAccessItemButtons and ContextSensitiveItemButtons.
// Form of the landed 0x004DF9CC.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CQuickAccessItemButtonGuiDef.h"
#pragma optimize("s", on)
template std::vector<CQuickAccessItemButtonGuiDef>::~vector();
