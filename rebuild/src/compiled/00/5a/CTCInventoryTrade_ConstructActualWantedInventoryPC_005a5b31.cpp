// CTCInventoryTrade::ConstructActualWantedInventoryPC() -- builds the screen of the items that the shop wants, for the mouse: one sub list per menu branch, the
//   counts, descriptions, subtitles and the hero's gold
// Leaf: ?ConstructActualWantedInventoryPC@CTCInventoryTrade@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A5B31, 3128 bytes; compiled for size.
// Name: Ego_r.pdb and FableWin.pdb, line 5764 of tc_inventory_trade.cpp.
// Callees: map<CComponent*,CList*>::clear 0x005B1C41 (WantedListsByCategory), ResetInventoryTradeItems 0x0059D9AD, GetBuildingThing
//   0x005BC4C4 + inline GetTC (bitset::test 0x00410DE0, CVectorMap::LowerBound 0x0040F020), CTCShop::GetWantedItemsList 0x00774100
//   (vector<long> by value), CManager::GetInstance 0x0041E5F2 / CreateComponent 0x0041DB1D, AttachToFrame 0x0059BB1B,
//   GetMenuBranchFromDefIndexPC 0x0059C0C6, AddWantedItemToListPC 0x0059D270, ConstructSubtitlesPC 0x0059E4D7,
//   RefreshEntriesAmountsAndAvailabilitiesPC 0x0059FAFE, CTCInventoryStats::GetXString 0x005CC772, GFIntToWideString 0x00405F00,
//   CDataBank::GetTextBySymbol 0x009C95E0, CBasicString<char>::operator==(const char*) 0x004115A0, the map<CComponent*,long>
//   ctor 0x004DF81D / dtor 0x004DD1C4, CCountedPointer<CComponent> ctor 0x00429C15 / Reset 0x00429C6F / dtor 0x004291DE.
// Option S thin row: the function stands in the unit 0x005A04F7 of the same source file, included below; no code of its own.
#include "../src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp"
