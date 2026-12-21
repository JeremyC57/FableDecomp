// CTCInventoryTrade::GetNumberOfSellItems -- the trade screen's count for an item component: ItemsToSell (+0x150)
// Leaf: ?GetNumberOfSellItems@CTCInventoryTrade@@QBEJPAVCComponent@NUISystem@@@Z
// Name: Ego_r.pdb (0x00439F38, release\ui_manager.obj) + FableWin.pdb (0x01B0A685, debug\ui_manager.obj), same spelling; both list the four
//   trade helpers in this order (GetNumberOfSellItems, GetNumberOfBuyItems, ..., RemoveFromItemSellList, RemoveFromItemBuyList).
// Retail: Fable.exe @ 0x0042CD3E, unaligned (size TU), thiscall; called by NUISystem::CManager::Action 0x0041E6D3, which binds this spelling.
// Body: find -> _M_find 0x0042B4F3; `it->second.second` (node +0x18), else -1, on ItemsToSell (+0x150) (Ego_r.pdb CTCInventoryTrade member; retail offset in engine/CTCInventoryTrade.h).
//   The twin 0x0042CD61 (ItemsToBuy +0x144) differs only in the member offset.
// Home linkage: Ego_r C13 line records put the body in tc_inventory_trade.hpp lines 151-158 (the class header), so retail's copy is a
//   pick-any COMDAT of the UI manager's TU: the body is the header's FABLE_RETAIL_CTCINVENTORYTRADE_ITEMLISTS_INLINE inline, and this
//   row emits it as the pick-any home through the address-of scaffolding helper (rule-3 home form (b)).
// Size TU: the pragma sits after the shared headers the class header includes and before the class header, so this inline member is
//   compiled for size as in retail while the STLport / string inlines keep their homes' state (??9_Rb_tree_base_iterator EQ 0x0041C830).
// Was the made-up ?FID_conflict_max_size@@YIKPAUFID_conflict_max_size_Overlay@@PAXK@Z (shared with the twin).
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
#pragma optimize("s", on)   // size TU (unaligned entry); after the shared headers so their inline copies keep their homes' state
#include "engine/CTCInventoryTrade.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member as this row's COMDAT; EXTRA_RULES 2026-11-20 form)
typedef long (CTCInventoryTrade::*GetNumberOfItemsPtr)(NUISystem::CComponent*) const;
template<GetNumberOfItemsPtr F> struct CAddressOfGetNumberOfSellItems { static GetNumberOfItemsPtr Get() { return F; } };
template struct CAddressOfGetNumberOfSellItems<&CTCInventoryTrade::GetNumberOfSellItems>;
}
