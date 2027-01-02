// Behaviour test of 0x005A3734, run on the object of the unit 0x005A04F7: the numbers of what the hero can buy are counted again: what is sold out, too dear or has no room does not count
#define ROW "005a3734"
#define PASS "005a3734_TEST PASS"
#define QUIET "GetDefGlobalIndexFromName,GetDefinitionManager"   // 0x0059B79A: its own test
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?RefreshBuyPossibilityNumbers@CTCInventoryTrade@@AAEXXZ")
static D Entry(const char* name) { Object* o = Named(name); return (D)(o ? o : Make(name, 0x400, t_CComponent))->at; }
// "ab" and counts: the entries a and b of a list stand for items 11, 12 .. with these counts.
static void List(D self, int at, const char* kind, const char* counts) { for (int i = 0; counts[i]; ++i) { char b[40]; sprintf(b, "%s %c", kind, 'a' + i); Put3(self + at, Entry(b), 12 + 3 * i, counts[i] - '0', false); } }
static const char* const g_counts[] = { "", "2", "3051", "10", "0", "41" };
static void Screen(D self) { D* v = (D*)Take(4); v[0] = (D)Make("the screen", 0x400, t_CComponent)->at; FIELD(self, 0xc, D) = (D)v; FIELD(self, 0x10, D) = FIELD(self, 0x14, D) = (D)(v + 1); }
static void Prepare(D self) { Screen(self); List(self, 0x144, "entry", g_counts[(int)A_("list", 2)]); if (A_("known", 1)) { Put3(self + 0x1b0, Entry("UI_TRADING_MENU_MELEE_ENTRY"), Word("Melee"), 9, true); Put3(self + 0x1b0, Entry("another branch"), Word("Other"), 8, true); } NewText(self + 0x1fc, "Cards"); }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { EndText(Named("this") ? (D)Named("this")->at + 0x1fc : 0); FIELD(Named("this")->at, 0x1fc, D) = 0; (void)r; }
static const Case g_cases[] = {
    { "old=0;IsSpecialCase=0", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') GetInventoryType(12) "
        "shop.GetCurrentSellPrice(12,1) inventory.IsSpaceInInventoryForItem(12) IsSpecialCase(12) GetInventoryCategory(12) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_MELEE_ENTRY') {this+1e4=3} "
        "GetInventoryType(18) shop.GetCurrentSellPrice(18,1) inventory.IsSpaceInInventoryForItem(18) IsSpecialCase(18) GetInventoryCategory(18) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_FEET_ENTRY') UI_TRADING_MENU_FEET_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() {this+1b4=3} {this+1e0=5} GetInventoryType(21) "
        "shop.GetCurrentSellPrice(21,1) inventory.IsSpaceInInventoryForItem(21) IsSpecialCase(21) GetInventoryCategory(21) GetUIInventoryCategory(21) GetUIInventoryCategory(21) GetUIInventoryCategory(21) "
        "GetUIInventoryCategory(21) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_PRODUCE_ENTRY') UI_TRADING_MENU_PRODUCE_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() {this+1b4=4} "
        "{this+1e8=1} UI_TRADING_MENU_MELEE_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(3) FindFirstChildOfType(6).SetValue('MeleeGetXStringGFIntToWideString(3)',1,1) another "
        "branch.FindFirstChildOfType(6) FindFirstChildOfType(6).SetValue('Other',1,1) UI_TRADING_MENU_FEET_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(5) FindFirstChildOfType(6).SetValue('Old "
        "titleGetXStringGFIntToWideString(5)',1,1) UI_TRADING_MENU_PRODUCE_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(1) FindFirstChildOfType(6).SetValue('Old "
        "titleGetXStringGFIntToWideString(1)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_GOODS_LIST') RefreshSubtitles(UI_TRADING_GOODS_LIST,this+1b0) GetXString() "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_CLOTHING_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_CLOTHING') GFIntToWideString(5) "
        "UI_TRADING_CLOTHING_TEXT.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(5)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Clothes_Subtitle') "
        "Clothes_Subtitle.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(5)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_WEAPONS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_WEAPONS') "
        "GFIntToWideString(3) UI_TRADING_WEAPONS_TEXT.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(3)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Weapons_Subtitle') "
        "Weapons_Subtitle.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(3)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_ITEMS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_ITEMS') "
        "GFIntToWideString(1) UI_TRADING_ITEMS_TEXT.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(1)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Items_Subtitle') "
        "Items_Subtitle.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(1)',1,1) texts.GetTextBySymbol('TEXT_GUI_MENU_BUY') GFIntToWideString(9) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_BUY_TEXT') UI_TRADING_BUY_TEXT.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(9)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Buy_Subtitle') "
        "Buy_Subtitle.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(9)',1,1) to buy: entry a=12*3 entry b=15*0 entry c=18*5 entry d=21*1; buyable: UI_TRADING_MENU_MELEE_ENTRY='Melee'*3 another "
        "branch='Other'*0 UI_TRADING_MENU_FEET_ENTRY='Old title'*5 UI_TRADING_MENU_PRODUCE_ENTRY='Old title'*1; open: the screen", "" },
    { "old=0;IsSpecialCase=0;known=0;GetCurrentSellPrice=700,701,1", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') GetInventoryType(12) "
        "shop.GetCurrentSellPrice(12,1) inventory.IsSpaceInInventoryForItem(12) IsSpecialCase(12) GetInventoryCategory(12) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_MELEE_ENTRY') "
        "UI_TRADING_MENU_MELEE_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() {this+1b4=1} {this+1e4=3} GetInventoryType(18) shop.GetCurrentSellPrice(18,1) GetInventoryType(21) "
        "shop.GetCurrentSellPrice(21,1) inventory.IsSpaceInInventoryForItem(21) IsSpecialCase(21) GetInventoryCategory(21) GetUIInventoryCategory(21) GetUIInventoryCategory(21) GetUIInventoryCategory(21) "
        "GetUIInventoryCategory(21) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_PRODUCE_ENTRY') UI_TRADING_MENU_PRODUCE_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() {this+1b4=2} "
        "{this+1e8=1} UI_TRADING_MENU_MELEE_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(3) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(3)',1,1) "
        "UI_TRADING_MENU_PRODUCE_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(1) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_GOODS_LIST') RefreshSubtitles(UI_TRADING_GOODS_LIST,this+1b0) GetXString() UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_CLOTHING_TEXT') "
        "texts.GetTextBySymbol('TEXT_GUI_MENU_CLOTHING') GFIntToWideString(0) UI_TRADING_CLOTHING_TEXT.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('Clothes_Subtitle') Clothes_Subtitle.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_WEAPONS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_WEAPONS') GFIntToWideString(3) "
        "UI_TRADING_WEAPONS_TEXT.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(3)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Weapons_Subtitle') "
        "Weapons_Subtitle.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(3)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_ITEMS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_ITEMS') "
        "GFIntToWideString(1) UI_TRADING_ITEMS_TEXT.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(1)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Items_Subtitle') "
        "Items_Subtitle.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(1)',1,1) texts.GetTextBySymbol('TEXT_GUI_MENU_BUY') GFIntToWideString(4) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_BUY_TEXT') UI_TRADING_BUY_TEXT.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(4)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Buy_Subtitle') "
        "Buy_Subtitle.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(4)',1,1) to buy: entry a=12*3 entry b=15*0 entry c=18*5 entry d=21*1; buyable: UI_TRADING_MENU_MELEE_ENTRY='Old title'*3 "
        "UI_TRADING_MENU_PRODUCE_ENTRY='Old title'*1; open: the screen", "" },
    { "old=0;IsSpecialCase=1,1,0;AlreadyHaveSpecial=0;IsSpaceInInventoryForItem=0", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') GetInventoryType(12) "
        "shop.GetCurrentSellPrice(12,1) inventory.IsSpaceInInventoryForItem(12) IsSpecialCase(12) AlreadyHaveSpecial(12) IsSpecialCase(12) {this+1f8=3} GetInventoryType(18) shop.GetCurrentSellPrice(18,1) "
        "inventory.IsSpaceInInventoryForItem(18) IsSpecialCase(18) GetInventoryType(21) shop.GetCurrentSellPrice(21,1) inventory.IsSpaceInInventoryForItem(21) IsSpecialCase(21) "
        "UI_TRADING_MENU_MELEE_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).SetValue('Melee',1,1) another branch.FindFirstChildOfType(6) FindFirstChildOfType(6).SetValue('Other',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_GOODS_LIST') RefreshSubtitles(UI_TRADING_GOODS_LIST,this+1b0) GetXString() UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_CLOTHING_TEXT') "
        "texts.GetTextBySymbol('TEXT_GUI_MENU_CLOTHING') GFIntToWideString(0) UI_TRADING_CLOTHING_TEXT.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('Clothes_Subtitle') Clothes_Subtitle.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_WEAPONS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_WEAPONS') GFIntToWideString(0) "
        "UI_TRADING_WEAPONS_TEXT.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Weapons_Subtitle') "
        "Weapons_Subtitle.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_ITEMS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_ITEMS') "
        "GFIntToWideString(0) UI_TRADING_ITEMS_TEXT.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Items_Subtitle') "
        "Items_Subtitle.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(0)',1,1) texts.GetTextBySymbol('TEXT_GUI_MENU_BUY') GFIntToWideString(0) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_BUY_TEXT') UI_TRADING_BUY_TEXT.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Buy_Subtitle') "
        "Buy_Subtitle.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(0)',1,1) to buy: entry a=12*3 entry b=15*0 entry c=18*5 entry d=21*1; buyable: UI_TRADING_MENU_MELEE_ENTRY='Melee'*0 another "
        "branch='Other'*0; open: the screen", "" },
    { "old=0;IsSpecialCase=1;AlreadyHaveSpecial=1,0;IsSpaceInInventoryForItem=0;UI_TRADING_MENU_BUY_ENTRY=0;known=0", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') GetInventoryType(12) "
        "shop.GetCurrentSellPrice(12,1) inventory.IsSpaceInInventoryForItem(12) IsSpecialCase(12) AlreadyHaveSpecial(12) GetInventoryType(18) shop.GetCurrentSellPrice(18,1) "
        "inventory.IsSpaceInInventoryForItem(18) IsSpecialCase(18) AlreadyHaveSpecial(18) IsSpecialCase(18) {this+1f8=5} GetInventoryType(21) shop.GetCurrentSellPrice(21,1) "
        "inventory.IsSpaceInInventoryForItem(21) IsSpecialCase(21) AlreadyHaveSpecial(21) IsSpecialCase(21) {this+1f8=6} the screen.FindChild('UI_SPECIALSHOP_MENU_BUY_ENTRY') "
        "UI_SPECIALSHOP_MENU_BUY_ENTRY.FindChild('UI_SPECIALSHOP_BUY_TEXT') GetXString() GFIntToWideString(6) UI_SPECIALSHOP_BUY_TEXT.SetValue('CardsGetXStringGFIntToWideString(6)',1,1) "
        "UI_SPECIALSHOP_MENU_BUY_ENTRY.FindChild('Spec_Subtitle') Spec_Subtitle.SetValue('CardsGetXStringGFIntToWideString(6)',1,1) to buy: entry a=12*3 entry b=15*0 entry c=18*5 entry d=21*1; open: the screen", "" },
    { "old=0;IsSpecialCase=0;IsSpaceInInventoryForItem=0;list=5", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') GetInventoryType(12) "
        "shop.GetCurrentSellPrice(12,1) inventory.IsSpaceInInventoryForItem(12) IsSpecialCase(12) GetInventoryType(15) shop.GetCurrentSellPrice(15,1) inventory.IsSpaceInInventoryForItem(15) IsSpecialCase(15) "
        "UI_TRADING_MENU_MELEE_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).SetValue('Melee',1,1) another branch.FindFirstChildOfType(6) FindFirstChildOfType(6).SetValue('Other',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_GOODS_LIST') RefreshSubtitles(UI_TRADING_GOODS_LIST,this+1b0) GetXString() UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_CLOTHING_TEXT') "
        "texts.GetTextBySymbol('TEXT_GUI_MENU_CLOTHING') GFIntToWideString(0) UI_TRADING_CLOTHING_TEXT.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('Clothes_Subtitle') Clothes_Subtitle.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_WEAPONS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_WEAPONS') GFIntToWideString(0) "
        "UI_TRADING_WEAPONS_TEXT.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Weapons_Subtitle') "
        "Weapons_Subtitle.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_ITEMS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_ITEMS') "
        "GFIntToWideString(0) UI_TRADING_ITEMS_TEXT.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Items_Subtitle') "
        "Items_Subtitle.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(0)',1,1) texts.GetTextBySymbol('TEXT_GUI_MENU_BUY') GFIntToWideString(0) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_BUY_TEXT') UI_TRADING_BUY_TEXT.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Buy_Subtitle') "
        "Buy_Subtitle.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(0)',1,1) to buy: entry a=12*4 entry b=15*1; buyable: UI_TRADING_MENU_MELEE_ENTRY='Melee'*0 another branch='Other'*0; open: the "
        "screen", "" },
    { "old=0;list=0;known=0;UI_TRADING_MENU_BUY_ENTRY=0", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') the "
        "screen.FindChild('UI_SPECIALSHOP_MENU_BUY_ENTRY') UI_SPECIALSHOP_MENU_BUY_ENTRY.FindChild('UI_SPECIALSHOP_BUY_TEXT') GetXString() GFIntToWideString(0) "
        "UI_SPECIALSHOP_BUY_TEXT.SetValue('CardsGetXStringGFIntToWideString(0)',1,1) UI_SPECIALSHOP_MENU_BUY_ENTRY.FindChild('Spec_Subtitle') Spec_Subtitle.SetValue('CardsGetXStringGFIntToWideString(0)',1,1) "
        "open: the screen", "" },
    { "old=0;IsSpecialCase=0;list=5;GetInventoryCategory=11;FindFirstChildOfType=1;known=0", "players.GetMainPlayer.PeekPControlledCreature() GetBuildingThing() {this+1e0=0} {this+1e4=0} {this+1e8=0} {this+1f8=0} the screen.FindChild('UI_TRADING_MENU_BUY_ENTRY') GetInventoryType(12) "
        "shop.GetCurrentSellPrice(12,1) inventory.IsSpaceInInventoryForItem(12) IsSpecialCase(12) GetInventoryCategory(12) GetUIInventoryCategory(12) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_TROPHIES_ENTRY') UI_TRADING_MENU_TROPHIES_ENTRY.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() {this+1b4=1} {this+1e8=4} "
        "GetInventoryType(15) shop.GetCurrentSellPrice(15,1) inventory.IsSpaceInInventoryForItem(15) IsSpecialCase(15) GetInventoryCategory(15) GetUIInventoryCategory(15) GetUIInventoryCategory(15) "
        "GetUIInventoryCategory(15) GetUIInventoryCategory(15) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_MENU_PRODUCE_ENTRY') UI_TRADING_MENU_PRODUCE_ENTRY.FindFirstChildOfType(6) "
        "FindFirstChildOfType(6).GetValue() {this+1b4=2} {this+1e8=5} UI_TRADING_MENU_TROPHIES_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(4) FindFirstChildOfType(6).SetValue('Old "
        "titleGetXStringGFIntToWideString(4)',1,1) UI_TRADING_MENU_PRODUCE_ENTRY.FindFirstChildOfType(6) GetXString() GFIntToWideString(1) FindFirstChildOfType(6).SetValue('Old "
        "titleGetXStringGFIntToWideString(1)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_GOODS_LIST') RefreshSubtitles(UI_TRADING_GOODS_LIST,this+1b0) GetXString() "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_CLOTHING_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_CLOTHING') GFIntToWideString(0) "
        "UI_TRADING_CLOTHING_TEXT.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Clothes_Subtitle') "
        "Clothes_Subtitle.SetValue('TEXT_GUI_MENU_CLOTHINGGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_WEAPONS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_WEAPONS') "
        "GFIntToWideString(0) UI_TRADING_WEAPONS_TEXT.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Weapons_Subtitle') "
        "Weapons_Subtitle.SetValue('TEXT_GUI_MENU_WEAPONSGetXStringGFIntToWideString(0)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_ITEMS_TEXT') texts.GetTextBySymbol('TEXT_GUI_MENU_ITEMS') "
        "GFIntToWideString(5) UI_TRADING_ITEMS_TEXT.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(5)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Items_Subtitle') "
        "Items_Subtitle.SetValue('TEXT_GUI_MENU_ITEMSGetXStringGFIntToWideString(5)',1,1) texts.GetTextBySymbol('TEXT_GUI_MENU_BUY') GFIntToWideString(5) "
        "UI_TRADING_MENU_BUY_ENTRY.FindChild('UI_TRADING_BUY_TEXT') UI_TRADING_BUY_TEXT.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(5)',1,1) UI_TRADING_MENU_BUY_ENTRY.FindChild('Buy_Subtitle') "
        "Buy_Subtitle.SetValue('TEXT_GUI_MENU_BUYGetXStringGFIntToWideString(5)',1,1) to buy: entry a=12*4 entry b=15*1; buyable: UI_TRADING_MENU_TROPHIES_ENTRY='Old title'*4 "
        "UI_TRADING_MENU_PRODUCE_ENTRY='Old title'*1; open: the screen", "" },
};
CASES
