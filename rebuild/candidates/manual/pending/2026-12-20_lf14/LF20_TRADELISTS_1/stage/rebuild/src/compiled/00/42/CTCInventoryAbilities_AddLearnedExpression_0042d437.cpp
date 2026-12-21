// CTCInventoryTrade::RemoveFromItemSellList -- the trade screen's item list entry removal: ItemSellLists (+0x20C)
// Leaf: ?RemoveFromItemSellList@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@@Z
// Name: Ego_r.pdb (0x0043A79F, release\ui_manager.obj) + FableWin.pdb (0x01B0A853, debug\ui_manager.obj), same spelling; both list the four
//   trade helpers in this order (GetNumberOfSellItems, GetNumberOfBuyItems, ..., RemoveFromItemSellList, RemoveFromItemBuyList).
// Retail: Fable.exe @ 0x0042D437, unaligned (size TU), thiscall; called by NUISystem::CManager::Action 0x0041E6D3, which binds this spelling.
// Body: map::erase(const key&) -> _Rb_tree::erase 0x0042CDE0 (key by reference: `lea eax,[esp+4] ; push eax`), on ItemSellLists (+0x20C) (Ego_r.pdb CTCInventoryTrade member; retail offset in engine/CTCInventoryTrade.h).
//   The twin 0x0042D44A (ItemBuyLists +0x200) differs only in the member offset.
// Home linkage: Ego_r C13 line records put the body in tc_inventory_trade.hpp lines 172-174 (the class header), so retail's copy is a
//   pick-any COMDAT of the UI manager's TU: the body is the header's FABLE_RETAIL_CTCINVENTORYTRADE_ITEMLISTS_INLINE inline, and this
//   row emits it as the pick-any home through the address-of scaffolding helper (rule-3 home form (b)).
// No size pragma, as at HEAD: the 19 bytes are the same at /O2, and the build's leafeq has no alignment accept (HEAD align 16 ->
//   align 1 would need R1c), so the row keeps HEAD's alignment (alignment debt: retail 0x0042D437 / 0x0042D44A are unaligned).
// Was the made-up ?Add@T@@QAEXH@Z (shared with the twin).
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_CLOSEINVENTORY
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYTRADE_ITEMLISTS_INLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CUTSCENE_SOUND_KEY_LOOKUP_PASS32
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/NHeroInformationScreens_CBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCInventoryTrade.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; EXTRA_RULES 2026-11-20 form)
typedef void (CTCInventoryTrade::*RemoveFromItemListPtr)(NUISystem::CComponent*);
template<RemoveFromItemListPtr F> struct CAddressOfRemoveFromItemSellList { static RemoveFromItemListPtr Get() { return F; } };
template struct CAddressOfRemoveFromItemSellList<&CTCInventoryTrade::RemoveFromItemSellList>;
}
