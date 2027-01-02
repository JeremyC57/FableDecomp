// CTCInventoryTrade::SellHighlightedItem() -- sells the highlighted item: the shop buys it at its current buy price, the hero is paid, the item leaves the
//   inventory. Then the trade lists are built again, also when nothing was highlighted
// Leaf: ?SellHighlightedItem@CTCInventoryTrade@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A3436, 331 bytes; compiled for size.
// Name: Ego_r.pdb and FableWin.pdb, line 2161 of tc_inventory_trade.cpp.
// Callees: NInventory::CTCInventoryBase::GetSelectedCategory 0x005BCACE, NInventory::CCategory::GetItemInSlotWithIndex 0x005BC9B0 (the inline
//   GetHighlightedItemIndex reads +0x24), GetBuildingThing 0x005BC4C4, std::bitset<274>::test 0x00410DE0 / the interface map LowerBound
//   0x0040F020 (the inline GetTC), CTCShop::GetCurrentBuyPrice 0x007742C0 / BuyItem 0x00774D20, CPlayer::GetPControlledCreature 0x00487DC0,
//   CTCHeroStats::AddMoney 0x0057B327, the virtual RemoveItemFromInventory (slot 79), ResetInventoryTradeItems 0x0059D9AD, InitialiseBuyableItems
//   0x005A30A1, InitialiseSellableItems 0x0059D820, GetHighlightedItem 0x005BCAE3, ResetInventoryAnim 0x005BCD2D,
//   SetNumberOfSelectedItemOwned 0x005BE284.
// Option S thin row: the function stands in the unit 0x005A04F7 of the same source file, included below; no code of its own.
#include "../src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp"
