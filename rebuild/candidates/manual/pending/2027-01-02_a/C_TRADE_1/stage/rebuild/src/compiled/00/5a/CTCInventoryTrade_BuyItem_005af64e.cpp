// CTCInventoryTrade::BuyItem() -- buys `count` of the item behind an entry of the buy list (pad): a tattoo or hair card is applied, a title is given to the
//   hero, anything else goes into the inventory and, if it can be sold again, joins the sell side. The stock of a normal item goes down, a special item never
//   runs out
// Leaf: ?BuyItem@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005AF64E, 2992 bytes; compiled for size.
// Name: Ego_r.pdb and FableWin.pdb, line 2636 of tc_inventory_trade.cpp.
// Callees: CTCInventoryStats::GetXString 0x005CC772, map<CComponent*,pair<long,long> >::operator[] 0x005B322B (ItemsToBuy),
//   IsSpecialCase 0x0059C983, CCharString(const char*,long) 0x0099EBF0 / () 0x0099E4B0 / copy 0x0099EC30 / = 0x0099EFB0 / ~ 0x0099EAE0,
//   RefreshNameAndTitle 0x0059CFBD, CPlayerManager::GetMainPlayer 0x00449970 (+0x1C) / CPlayer::GetPControlledCreature 0x00487DC0,
//   CTCInventoryItem::GetInventoryType 0x005D99D0 / GetTattooCardDef 0x005D9AA0 / GetHairCardDef 0x005D9A10 / IsWeapon 0x005D97F0 /
//   IsSellable 0x005D9B30 / GetDescription 0x005D95C0, bitset::test 0x00410DE0 + CVectorMap::LowerBound 0x0040F020 (the inline
//   GetTC on the hero, the trading thing and the parent thing), IsSpaceInInventoryForItem 0x005BF2ED, CDeletion() 0x0042BED4 /
//   copy 0x0042CD84 / ~list<CComponent*> 0x0042ABCA, GetBuildingThing 0x005BC4C4, CTCShop::GetCurrentSellPrice 0x007743B0 / SellItem
//   0x00774730 / IsTitleShop 0x00772590 / IsTattooShop 0x00772510 / IsBarberShop 0x00772490, CTCBase::GetDefinitionManager 0x006869D0,
//   CDefinitionManager::GetDef<CThingBaseDef> 0x0042AF3C and CDefClassBase::GetSubDef<CHeroTitleDef> 0x005B1E5A, CTCHeroStats::AddMoney 0x0057B327, ApplyTattooCard 0x005AD305, RefreshBuyPossibility 0x005A9A87, ApplyHairCard
//   0x0059D9C2, CTCHero::SetTitle 0x006CA400, GetMenuBranchFromDefIndex 0x0059B79A, CWideString () 0x0099AED0 /
//   copy 0x0099B720 / = 0x0099B7D0 / += 0x0099B8D0 / ~ 0x0099B510, operator+(const CWideString&,const CWideString&) 0x0099BE70
//   (__fastcall, hidden result), CDataBank::GetTextBySymbol 0x009C95E0 (the text bank: CMainGameComponent::Get() +0x14),
//   GFIntToWideString 0x00405F00, _Rb_global::_M_increment 0x004292C0, _Rb_tree::find 0x005B1A8D (NumSellableThings) / 0x005B1A43
//   (SellListsByCategory), map<CComponent*,pair<CWideString,long> >::operator[] 0x005B3100, map<CComponent*,CList*>::operator[]
//   0x005B3076, RefreshSubtitles 0x0059E108, AddSellItemToList 0x0059ED42, CManager::GetInstance 0x0041E5F2 / CreateComponent
//   0x0041DB1D, CCountedPointer<CComponent>(T*) 0x00429C15 / ~ 0x004291DE, AlreadyHaveSpecial 0x0059FC17, RefreshDescriptions
//   0x005AE6AF, UpdateBuyActionsList 0x0059DE04, UpdateSellActionsList 0x0059DE76, RefreshEntriesAmountsAndAvailabilities 0x0059DB82.
//   Virtual: CComponent::FindChild 3 (CCharString by value), FindFirstChildOfType 9, AddChildDynamically 60 (+0xF0), SetDeletion 62
//   (+0xF8), SetName 83 (+0x14C), MakeUnavailableDynamically 93 (+0x174), MakeAvailableDynamically 95 (+0x17C), CText::GetValue 142
//   (+0x238) / SetValue 144 (+0x240), CList::InitialiseOffsets 156 (+0x270), CTCInventoryBase::AddItemToInventory(long,long,bool,
//   bool,long,bool) 81 (+0x144), CObservable::SetEvent 0 (the UI manager).
// Option S thin row: the function stands in the unit 0x005A04F7 of the same source file, included below; no code of its own.
#include "../src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp"
