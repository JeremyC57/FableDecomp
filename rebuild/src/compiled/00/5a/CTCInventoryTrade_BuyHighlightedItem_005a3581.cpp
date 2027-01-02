// CTCInventoryTrade::BuyHighlightedItem() -- buys the highlighted item when the hero can pay for it and has room for it, then builds the trade lists again
// Leaf: ?BuyHighlightedItem@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A3581, 435 bytes; compiled for size.
// Name: Ego_r.pdb and FableWin.pdb, line 2215 of tc_inventory_trade.cpp.
// Callees: GetSelectedCategory 0x005BCACE, CCategory::GetItemInSlotWithIndex 0x005BC9B0 (the inline GetHighlightedItemIndex reads +0x24),
//   GetBuildingThing 0x005BC4C4, bitset::test 0x00410DE0 + LowerBound 0x0040F020 (the inline GetTC), CTCShop::GetCurrentSellPrice
//   0x007743B0 / SellItem 0x00774730, GetMainPlayer 0x00449960, CPlayer::GetPControlledCreature 0x00487DC0,
//   CTCInventoryItem::GetInventoryType 0x005D99D0, IsSpaceInInventoryForItem 0x005BF2ED, CTCHeroStats::AddMoney 0x0057B327, the virtual
//   AddItemToInventory(long, long, bool, bool, long, bool), ResetInventoryTradeItems 0x0059D9AD, InitialiseBuyableItems 0x005A30A1,
//   InitialiseSellableItems 0x0059D820, GetHighlightedItem 0x005BCAE3, ResetInventoryAnim 0x005BCD2D, SetNumberOfSelectedItemOwned
//   0x005BE284, the CRT free thunk 0x00BFEA14 (the item vector's storage).
// Option S thin row: the function stands in the unit 0x005A04F7 of the same source file, included below; no code of its own.
#include "../src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp"
