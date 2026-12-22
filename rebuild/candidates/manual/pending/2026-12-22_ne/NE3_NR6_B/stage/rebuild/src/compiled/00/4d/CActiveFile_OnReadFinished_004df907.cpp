// std::vector<CShopItemDef>::~vector() -- destroy the elements, free the block
// Leaf: ??1?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF907, 35 bytes.
// Identity: called twice by ~CShopDef 0x004E26F1 for the members DefaultStock and StockCategoryDefaults (Ego_r.pdb).
// Form of the landed 0x004DFA35.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CShopItemDef.h"
#pragma optimize("s", on)

template std::vector<CShopItemDef >::~vector();
