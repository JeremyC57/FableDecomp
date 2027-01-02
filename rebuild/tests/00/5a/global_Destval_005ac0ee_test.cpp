// Behaviour test of 0x005AC0EE, run on the object of the unit 0x005A04F7: the old components go, then the screen of what the hero can sell is made
#define ROW "005ac0ee"
#define PASS "005ac0ee_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?OpenActualSellInventoryPC@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make("top list", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=1;stock=0;children=0;kids=0;GetTattooCardDef=0;GetHairCardDef=0;", "DeleteComponents() {this+210=0} RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) GetBuildingThing() shop.IsBarberShop() {this+148=0} {this+170=11} {this+1a8=0} GetBuildingThing() "
        "shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) "
        "GetHairCardDef(11) def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() {this+1a8=1} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) "
        "GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() {this+1a8=2} GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetTattooCardDef(12) GetHairCardDef(12) def12.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(112) shop.IsTitleShop() {this+1a8=3} "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() "
        "IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,1) IsBuyable(12) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(12,0,-1,1) IsBuyable(14) GetCategoryWithIndex(0) "
        "GetCategoryWithIndex(0).AddItem(14,0,-1,1) {this+168=3} GetTattooCardDef(11) GetHairCardDef(11) GetTattooCardDef(12) GetHairCardDef(12) GetTattooCardDef(14) GetHairCardDef(14) {this+148=3} "
        "{this+154=0} {this+184=0} top list.FindChild('PC_MENU_ENTRY_TRADE_SELL') GetInstance.CreateComponent('PC_TRADING_GOODS_LIST',0) {this+224=PC_TRADING_GOODS_LIST} PC_TRADING_GOODS_LIST.Initialise() top "
        "list.FindChild('PC_MENU_ENTRY_TRADE_SELL') AttachToFrame(PC_MENU_ENTRY_TRADE_SELL) PC_TRADING_GOODS_LIST.FindChild('PC_UI_INACTIVE_FRAME') PC_TRADING_GOODS_LIST.FindChild('PC_DESCRIPTION_VIEWPORT') "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) GetInstance.CreateComponent('PC_TRADE_SELL_TITLE',0) PC_TRADING_GOODS_LIST.AddNonScrollingChildDynamically(PC_TRADE_SELL_TITLE*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_SELL_TITLE) {this+1d4=0} {this+1d8=0} {this+1dc=0} GetXString() texts.GetTextBySymbol('TEXT_GUI_MENU_SELL') GFIntToWideString(0) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_CLOTHING_LIST') PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_WEAPONS_LIST') PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_ITEMS_LIST') "
        "ConstructSubtitlesPC(PC_TRADING_GOODS_LIST,this+1bc,PC_UI_INACTIVE_FRAME) PC_TRADING_GOODS_LIST.FindChild('PC_GOLD_AMOUNT_TRADE_SCREEN') players.GetMainPlayer.PeekPControlledCreature() "
        "GFIntToWideString(700) PC_GOLD_AMOUNT_TRADE_SCREEN.SetValue('GFIntToWideString(700)',1,1) PC_TRADING_GOODS_LIST.ChangeState(5) {this+c=mem} {this+10=static} {this+14=static} shop.IsTitleShop() "
        "PC_TRADE_SELL_TITLE.end(1) to buy: 0=11*1 1=12*1 2=14*1; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: 11=204 12=102 14=309; buyable: old entry='Old'*6; sellable: old "
        "entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; open: PC_TRADING_GOODS_LIST", "497 def111|497 def11|708 def114|708 def14|919 def112|919 def12|1117 def114|1117 def14|1315 def111|1315 def11|1513 def114|1513 def14|" },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;items=1;stock=1;children=0;kids=1;GetTattooCardDef=0;GetHairCardDef=0;", "DeleteComponents() {this+210=0} RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) GetBuildingThing() shop.IsBarberShop() shop.IsTattooShop() shop.IsTitleShop() InitialiseSellableItems() "
        "GetAllItems([]) GetTattooCardDef(11) GetHairCardDef(11) {this+148=0} {this+170=11} {this+1a8=0} GetBuildingThing() shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() "
        "inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) def11.Part('CHeroTitleDef') "
        "definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,2) GetTattooCardDef(13) GetHairCardDef(13) "
        "shop.GetMaxStock(13) GetTattooCardDef(15) GetHairCardDef(15) shop.GetMaxStock(15) IsBuyable(16) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(16,0,-1,2) {this+168=4} GetTattooCardDef(11) "
        "GetHairCardDef(11) GetTattooCardDef(16) GetHairCardDef(16) {this+148=2} {this+154=0} {this+184=0} top list.FindChild('PC_MENU_ENTRY_TRADE_SELL') GetInstance.CreateComponent('PC_TRADING_GOODS_LIST',0) "
        "{this+224=PC_TRADING_GOODS_LIST} PC_TRADING_GOODS_LIST.Initialise() top list.FindChild('PC_MENU_ENTRY_TRADE_SELL') AttachToFrame(PC_MENU_ENTRY_TRADE_SELL) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_UI_INACTIVE_FRAME') PC_TRADING_GOODS_LIST.FindChild('PC_DESCRIPTION_VIEWPORT') PC_UI_INACTIVE_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) "
        "GetInstance.CreateComponent('PC_TRADE_SELL_TITLE',0) PC_TRADING_GOODS_LIST.AddNonScrollingChildDynamically(PC_TRADE_SELL_TITLE*1) PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_SELL_TITLE) "
        "{this+1d4=0} {this+1d8=0} {this+1dc=0} branch(11,PC_TRADING_GOODS_LIST,out) GetInstance.CreateComponent('PC_SUB_LIST',0) PC_SUB_LIST.SetName('Category_Child_Sell_List') branch "
        "2a.AddChildDynamically(PC_SUB_LIST*1) PC_SUB_LIST.InitialiseOffsets(1) {this+184=1} PC_SUB_LIST.end(1) {this+1c0=0} branch(11,PC_TRADING_GOODS_LIST,out) "
        "AddSellItemToListPC(PC_UI_INACTIVE_FRAME,11,100,PC_SUB_LIST,PC_DESCRIPTION_VIEWPORT,1) {this+1c0=1} {this+1dc=100} branch 2a.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() GetXString() "
        "GFIntToWideString(100) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(100)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_CLOTHING') PC_TEXT_CLOTHING.GetValue() GetXString() "
        "GFIntToWideString(0) PC_TEXT_CLOTHING.SetValue('Old titleGetXStringGFIntToWideString(0)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_WEAPONS') PC_TEXT_WEAPONS.GetValue() GetXString() "
        "GFIntToWideString(0) PC_TEXT_WEAPONS.SetValue('Old titleGetXStringGFIntToWideString(0)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_ITEMS') PC_TEXT_ITEMS.GetValue() GetXString() "
        "GFIntToWideString(100) PC_TEXT_ITEMS.SetValue('Old titleGetXStringGFIntToWideString(100)',1,1) GetXString() texts.GetTextBySymbol('TEXT_GUI_MENU_SELL') GFIntToWideString(100) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_CLOTHING_LIST') GetInstance.CreateComponent('PC_TRADE_SELL_DESC',0) PC_TRADING_CLOTHING_LIST.a.AddChildDynamically(PC_TRADE_SELL_DESC*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_SELL_DESC) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_TRADE_SELL_DESC) PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_WEAPONS_LIST') "
        "GetInstance.CreateComponent('PC_TRADE_SELL_DESC',0) PC_TRADE_SELL_DESC.end(1) PC_TRADING_WEAPONS_LIST.a.AddChildDynamically(PC_TRADE_SELL_DESC#2*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_SELL_DESC#2) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_TRADE_SELL_DESC#2) PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_ITEMS_LIST') "
        "GetInstance.CreateComponent('PC_TRADE_SELL_DESC',0) PC_TRADE_SELL_DESC#2.end(1) PC_TRADING_ITEMS_LIST.a.AddChildDynamically(PC_TRADE_SELL_DESC#3*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_SELL_DESC#3) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_TRADE_SELL_DESC#3) ConstructSubtitlesPC(PC_TRADING_GOODS_LIST,this+1bc,PC_UI_INACTIVE_FRAME) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_GOLD_AMOUNT_TRADE_SCREEN') players.GetMainPlayer.PeekPControlledCreature() GFIntToWideString(700) "
        "PC_GOLD_AMOUNT_TRADE_SCREEN.SetValue('GFIntToWideString(700)',1,1) PC_TRADING_GOODS_LIST.ChangeState(5) {this+c=mem} {this+10=static} {this+14=static} shop.IsTitleShop() shop.IsTattooShop() "
        "shop.IsBarberShop() RefreshEntriesAmountsAndAvailabilitiesPC(PC_TRADING_GOODS_LIST,this+180) PC_TRADE_SELL_TITLE.end(1) PC_TRADE_SELL_DESC#3.end(1) to buy: 0=11*2 1=16*2; sell lists: branch "
        "2a=PC_SUB_LIST; buy lists: old entry=old entry; wanted lists: old entry=old entry; buyable: old entry='Old'*6; sellable: branch 2a='Old title'*100; wanted: old entry='Old'*6; buy entries: old "
        "entry=old entry; open: PC_TRADING_GOODS_LIST not in stock: 13 15", "605 def111|605 def11|" },
};
CASES
