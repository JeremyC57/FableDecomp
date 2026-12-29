// CTCInventoryTrade::ResetInventoryTradeItems() -- empties both trade categories: every entry of the sell category (12), then of the buy category (11)
// NFB3 trade (acctB_b12a4, 2026-12-08): 0x0059D9AD is ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ (Ego_r.pdb 0x0060C1A9, 21 bytes in
//   tc_inventory_trade.obj + FableWin.pdb 0x02314855); `ResetTradeLists` is in no PDB set. Declared through engine/CTCInventoryTrade.h's existing
//   opt-in FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29 (as 0x005ACEDA).
// Leaf: ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0059D9AD, 21 bytes: `push 0Ch ; call RemoveAllItemsFromCategory ; push 0Bh ; call` with `this` kept in esi.
// History: agentNF89 (q11166) named this ?ResetTradeLists@CTCInventoryTrade@@QAEXXZ (in no PDB set); NFB3 respelt it and its 7 landed callers. Its callee 0x0059CF49 is
//   ?RemoveAllItemsFromCategory@CTCInventoryTrade@@QAEXW4EInventoryCategoryIdentifier@NInventory@@@Z with the PDB enumerators
//   INVENTORY_CATEGORY_IDENTIFIER_TRADE_SELL (12) / _TRADE_BUY (11). Was the CMemoryAllocator::ClearPerformanceStats / Clear(int) stand-in
//   (catalog CTCInventoryTrade::ResetTradeList).
// Size mode: 0x0059D9AD is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CCATEGORY_CATEGORYIDENTIFIER
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_TRADECATEGORY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_TRADE_RESET_ORIGINAL_PASS29   // NFB3: ?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ (0x0059D9AD)
#include "engine/CTCInventoryTrade.h"
void CTCInventoryTrade::ResetInventoryTradeItems()
{
    RemoveAllItemsFromCategory(NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_SELL);
    RemoveAllItemsFromCategory(NInventory::INVENTORY_CATEGORY_IDENTIFIER_TRADE_BUY);
}
