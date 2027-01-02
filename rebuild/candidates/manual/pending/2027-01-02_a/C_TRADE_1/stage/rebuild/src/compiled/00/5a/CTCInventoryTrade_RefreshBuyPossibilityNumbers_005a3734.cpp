// CTCInventoryTrade::RefreshBuyPossibilityNumbers() -- counts again what the hero can buy (pad), that is what he can pay for and has room for, or a special
//   item that he does not own: for each branch, for clothing, weapons, items and special items; writes the numbers behind the captions
// Leaf: ?RefreshBuyPossibilityNumbers@CTCInventoryTrade@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005A3734, 1811 bytes; compiled for size.
// Name: Ego_r.pdb and FableWin.pdb, line 3656 of tc_inventory_trade.cpp.
// Callees: CPlayerManager::GetMainPlayer const 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0, bitset::test 0x00410DE0 +
//   CVectorMap::LowerBound 0x004365B0 (const) / 0x0040F020, GetBuildingThing 0x005BC4C4, _Rb_global::_M_increment 0x004292C0,
//   CTCInventoryItem::GetInventoryType 0x005D99D0, CTCShop::GetCurrentSellPrice 0x007743B0, IsSpaceInInventoryForItem 0x005BF2ED,
//   IsSpecialCase 0x0059C983, AlreadyHaveSpecial 0x0059FC17, GetMenuBranchFromDefIndex 0x0059B79A,
//   _Rb_tree::find 0x005B1A8D / map<CComponent*,pair<CWideString,long> >::operator[] 0x005B3100, CWideString copy 0x0099B720 /
//   = 0x0099B7D0 / += 0x0099B8D0 / ~ 0x0099B510, CTCInventoryStats::GetXString 0x005CC772, GFIntToWideString 0x00405F00,
//   RefreshSubtitles 0x0059E108, CDataBank::GetTextBySymbol 0x009C95E0, operator+ 0x0099BE70, CCharString 0x0099EBF0 / copy
//   0x0099EC30 / ~ 0x0099EAE0. Virtual: CComponent::FindChild 3, FindFirstChildOfType 9, CText::GetValue 142 / SetValue 144.
// Option S thin row: the function stands in the unit 0x005A04F7 of the same source file, included below; no code of its own.
#include "../src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp"
