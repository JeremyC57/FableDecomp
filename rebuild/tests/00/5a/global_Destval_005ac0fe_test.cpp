// Behaviour test of 0x005AC0FE, run on the object of the unit 0x005A04F7: the old components go, then the screen of what the shop wants is made
#define ROW "005ac0fe"
#define PASS "005ac0fe_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?OpenActualWantedInventoryPC@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make("top list", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "wanted=0;children=0;kids=0", "DeleteComponents() {this+19c=0} RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) GetBuildingThing() shop.GetWantedItemsList() top list.FindChild('PC_MENU_ENTRY_TRADE_WANTED') "
        "GetInstance.CreateComponent('PC_TRADING_GOODS_LIST',0) {this+224=PC_TRADING_GOODS_LIST} PC_TRADING_GOODS_LIST.Initialise() top list.FindChild('PC_MENU_ENTRY_TRADE_WANTED') "
        "AttachToFrame(PC_MENU_ENTRY_TRADE_WANTED) PC_TRADING_GOODS_LIST.FindChild('PC_UI_INACTIVE_FRAME') PC_TRADING_GOODS_LIST.FindChild('PC_DESCRIPTION_VIEWPORT') "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) GetInstance.CreateComponent('PC_TRADE_WANTED_TITLE',0) PC_TRADING_GOODS_LIST.AddNonScrollingChildDynamically(PC_TRADE_WANTED_TITLE*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_WANTED_TITLE) {this+1ec=0} {this+1f0=0} {this+1f4=0} GetXString() texts.GetTextBySymbol('TEXT_GUI_MENU_WANTED') GFIntToWideString(0) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_CLOTHING_LIST') PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_WEAPONS_LIST') PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_ITEMS_LIST') "
        "ConstructSubtitlesPC(PC_TRADING_GOODS_LIST,this+1c8,PC_UI_INACTIVE_FRAME) PC_TRADING_GOODS_LIST.FindChild('PC_GOLD_AMOUNT_TRADE_SCREEN') players.GetMainPlayer.PeekPControlledCreature() "
        "GFIntToWideString(700) PC_GOLD_AMOUNT_TRADE_SCREEN.SetValue('GFIntToWideString(700)',1,1) PC_TRADING_GOODS_LIST.ChangeState(5) {this+c=mem} {this+10=static} {this+14=static} shop.IsTitleShop() "
        "PC_TRADE_WANTED_TITLE.end(1) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; special: old entry=old entry; buyable: old "
        "entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; open: PC_TRADING_GOODS_LIST", "" },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;wanted=3;children=0;kids=1", "DeleteComponents() {this+19c=0} RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) GetBuildingThing() shop.GetWantedItemsList() top list.FindChild('PC_MENU_ENTRY_TRADE_WANTED') "
        "GetInstance.CreateComponent('PC_TRADING_GOODS_LIST',0) {this+224=PC_TRADING_GOODS_LIST} PC_TRADING_GOODS_LIST.Initialise() top list.FindChild('PC_MENU_ENTRY_TRADE_WANTED') "
        "AttachToFrame(PC_MENU_ENTRY_TRADE_WANTED) PC_TRADING_GOODS_LIST.FindChild('PC_UI_INACTIVE_FRAME') PC_TRADING_GOODS_LIST.FindChild('PC_DESCRIPTION_VIEWPORT') "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) GetInstance.CreateComponent('PC_TRADE_WANTED_TITLE',0) PC_TRADING_GOODS_LIST.AddNonScrollingChildDynamically(PC_TRADE_WANTED_TITLE*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_WANTED_TITLE) {this+1ec=0} {this+1f0=0} {this+1f4=0} branch(11,PC_TRADING_GOODS_LIST,out) branch(12,PC_TRADING_GOODS_LIST,out) "
        "branch(13,PC_TRADING_GOODS_LIST,out) GetInstance.CreateComponent('PC_SUB_LIST',0) branch 2a.AddChildDynamically(PC_SUB_LIST*1) PC_SUB_LIST.InitialiseOffsets(1) {this+19c=1} PC_SUB_LIST.end(1) "
        "GetInstance.CreateComponent('PC_SUB_LIST',0) branch 0b.AddChildDynamically(PC_SUB_LIST#2*1) PC_SUB_LIST#2.InitialiseOffsets(1) {this+19c=2} PC_SUB_LIST#2.end(1) "
        "GetInstance.CreateComponent('PC_SUB_LIST',0) branch 1a.AddChildDynamically(PC_SUB_LIST#3*1) PC_SUB_LIST#3.InitialiseOffsets(1) {this+19c=3} PC_SUB_LIST#3.end(1) {this+1cc=0} "
        "branch(11,PC_TRADING_GOODS_LIST,out) AddWantedItemToListPC(PC_UI_INACTIVE_FRAME,11,PC_SUB_LIST,PC_DESCRIPTION_VIEWPORT) {this+1cc=1} {this+1f4=1} branch(12,PC_TRADING_GOODS_LIST,out) "
        "AddWantedItemToListPC(PC_UI_INACTIVE_FRAME,12,PC_SUB_LIST#2,PC_DESCRIPTION_VIEWPORT) {this+1cc=2} {this+1ec=1} branch(13,PC_TRADING_GOODS_LIST,out) "
        "AddWantedItemToListPC(PC_UI_INACTIVE_FRAME,13,PC_SUB_LIST#3,PC_DESCRIPTION_VIEWPORT) {this+1cc=3} {this+1f0=1} branch 2a.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() GetXString() "
        "GFIntToWideString(1) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) branch 0b.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() GetXString() "
        "GFIntToWideString(1) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) branch 1a.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() GetXString() "
        "GFIntToWideString(1) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_CLOTHING') PC_TEXT_CLOTHING.GetValue() GetXString() "
        "GFIntToWideString(1) PC_TEXT_CLOTHING.SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_WEAPONS') PC_TEXT_WEAPONS.GetValue() GetXString() "
        "GFIntToWideString(1) PC_TEXT_WEAPONS.SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_ITEMS') PC_TEXT_ITEMS.GetValue() GetXString() "
        "GFIntToWideString(1) PC_TEXT_ITEMS.SetValue('Old titleGetXStringGFIntToWideString(1)',1,1) GetXString() texts.GetTextBySymbol('TEXT_GUI_MENU_WANTED') GFIntToWideString(3) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_CLOTHING_LIST') GetInstance.CreateComponent('PC_TRADE_WANTED_DESC',0) PC_TRADING_CLOTHING_LIST.a.AddChildDynamically(PC_TRADE_WANTED_DESC*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_WANTED_DESC) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_TRADE_WANTED_DESC) PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_WEAPONS_LIST') "
        "GetInstance.CreateComponent('PC_TRADE_WANTED_DESC',0) PC_TRADE_WANTED_DESC.end(1) PC_TRADING_WEAPONS_LIST.a.AddChildDynamically(PC_TRADE_WANTED_DESC#2*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_WANTED_DESC#2) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_TRADE_WANTED_DESC#2) PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_ITEMS_LIST') "
        "GetInstance.CreateComponent('PC_TRADE_WANTED_DESC',0) PC_TRADE_WANTED_DESC#2.end(1) PC_TRADING_ITEMS_LIST.a.AddChildDynamically(PC_TRADE_WANTED_DESC#3*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_WANTED_DESC#3) PC_DESCRIPTION_VIEWPORT.AddFakeChild(PC_TRADE_WANTED_DESC#3) ConstructSubtitlesPC(PC_TRADING_GOODS_LIST,this+1c8,PC_UI_INACTIVE_FRAME) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_GOLD_AMOUNT_TRADE_SCREEN') players.GetMainPlayer.PeekPControlledCreature() GFIntToWideString(700) "
        "PC_GOLD_AMOUNT_TRADE_SCREEN.SetValue('GFIntToWideString(700)',1,1) PC_TRADING_GOODS_LIST.ChangeState(5) {this+c=mem} {this+10=static} {this+14=static} shop.IsTitleShop() shop.IsTattooShop() "
        "shop.IsBarberShop() RefreshEntriesAmountsAndAvailabilitiesPC(PC_TRADING_GOODS_LIST,this+198) PC_TRADE_WANTED_TITLE.end(1) PC_TRADE_WANTED_DESC#3.end(1) to buy: old entry=55*6; to sell: old "
        "entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: branch 2a=PC_SUB_LIST branch 0b=PC_SUB_LIST#2 branch 1a=PC_SUB_LIST#3; special: old entry=old entry; "
        "buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: branch 2a='Old title'*1 branch 0b='Old title'*1 branch 1a='Old title'*1; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; open: PC_TRADING_GOODS_LIST", "" },
};
CASES
