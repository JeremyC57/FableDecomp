// Behaviour test of 0x005AE972, run on the object of the unit 0x005A04F7: the old components go, then the screen of what the hero can buy is made, for a normal or a special shop
#define ROW "005ae972"
#define PASS "005ae972_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?OpenActualBuyInventoryPC@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make(A_("special", 0) ? "PC_TOP_LEVEL_BARBER_LIST" : "PC_TOP_LEVEL_TRADE_LIST", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=0;stock=1;children=0;kids=0", "DeleteComponents() PC_TOP_LEVEL_TRADE_LIST.GetName() {this+204=0} RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) GetBuildingThing() {this+170=11} {this+1a8=0} GetBuildingThing() "
        "shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,2) GetTattooCardDef(13) "
        "GetHairCardDef(13) shop.GetMaxStock(13) GetTattooCardDef(15) GetHairCardDef(15) shop.GetMaxStock(15) IsBuyable(16) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(16,0,-1,2) {this+168=4} "
        "GetTattooCardDef(11) GetHairCardDef(11) GetTattooCardDef(16) GetHairCardDef(16) {this+148=0} {this+190=0} PC_TOP_LEVEL_TRADE_LIST.FindChild('PC_MENU_ENTRY_TRADE_BUY') "
        "GetInstance.CreateComponent('PC_TRADING_GOODS_LIST',0) {this+224=PC_TRADING_GOODS_LIST} PC_TRADING_GOODS_LIST.Initialise() PC_TOP_LEVEL_TRADE_LIST.FindChild('PC_MENU_ENTRY_TRADE_BUY') "
        "AttachToFrame(PC_MENU_ENTRY_TRADE_BUY) PC_TRADING_GOODS_LIST.FindChild('PC_UI_INACTIVE_FRAME') PC_TRADING_GOODS_LIST.FindChild('PC_DESCRIPTION_VIEWPORT') "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_DESCRIPTION_VIEWPORT) GetInstance.CreateComponent('PC_TRADE_BUY_TITLE',0) PC_TRADING_GOODS_LIST.AddNonScrollingChildDynamically(PC_TRADE_BUY_TITLE*1) "
        "PC_UI_INACTIVE_FRAME.AddPositionChild(PC_TRADE_BUY_TITLE) {this+1e0=0} {this+1e4=0} {this+1e8=0} branch(11,PC_TRADING_GOODS_LIST,out) branch(16,PC_TRADING_GOODS_LIST,out) "
        "branch(13,PC_TRADING_GOODS_LIST,out) branch(15,PC_TRADING_GOODS_LIST,out) GetInstance.CreateComponent('PC_SUB_LIST',0) branch 2a.AddChildDynamically(PC_SUB_LIST*1) PC_SUB_LIST.InitialiseOffsets(1) "
        "{this+190=1} PC_SUB_LIST.end(1) GetInstance.CreateComponent('PC_SUB_LIST',0) branch 1b.AddChildDynamically(PC_SUB_LIST#2*1) PC_SUB_LIST#2.InitialiseOffsets(1) {this+190=2} PC_SUB_LIST#2.end(1) "
        "GetInstance.CreateComponent('PC_SUB_LIST',0) branch 1a.AddChildDynamically(PC_SUB_LIST#3*1) PC_SUB_LIST#3.InitialiseOffsets(1) {this+190=3} PC_SUB_LIST#3.end(1) "
        "GetInstance.CreateComponent('PC_SUB_LIST',0) branch 0a.AddChildDynamically(PC_SUB_LIST#4*1) PC_SUB_LIST#4.InitialiseOffsets(1) {this+190=4} PC_SUB_LIST#4.end(1) {this+1b4=0} "
        "branch(11,PC_TRADING_GOODS_LIST,out) AddBuyItemToListPC(PC_UI_INACTIVE_FRAME,11,2,PC_SUB_LIST,PC_DESCRIPTION_VIEWPORT,1) {this+1b4=1} {this+1e8=2} branch(16,PC_TRADING_GOODS_LIST,out) "
        "AddBuyItemToListPC(PC_UI_INACTIVE_FRAME,16,2,PC_SUB_LIST#2,PC_DESCRIPTION_VIEWPORT,1) {this+1b4=2} {this+1e4=2} branch 2a.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() GetXString() "
        "GFIntToWideString(2) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(2)',1,1) branch 1b.FindFirstChildOfType(6) FindFirstChildOfType(6).GetValue() GetXString() "
        "GFIntToWideString(2) FindFirstChildOfType(6).SetValue('Old titleGetXStringGFIntToWideString(2)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_CLOTHING') PC_TEXT_CLOTHING.GetValue() GetXString() "
        "GFIntToWideString(0) PC_TEXT_CLOTHING.SetValue('Old titleGetXStringGFIntToWideString(0)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_WEAPONS') PC_TEXT_WEAPONS.GetValue() GetXString() "
        "GFIntToWideString(2) PC_TEXT_WEAPONS.SetValue('Old titleGetXStringGFIntToWideString(2)',1,1) PC_TRADING_GOODS_LIST.FindChild('PC_TEXT_ITEMS') PC_TEXT_ITEMS.GetValue() GetXString() "
        "GFIntToWideString(2) PC_TEXT_ITEMS.SetValue('Old titleGetXStringGFIntToWideString(2)',1,1) branch(13,PC_TRADING_GOODS_LIST,out) "
        "AddBuyItemToListPC(PC_UI_INACTIVE_FRAME,13,0,PC_SUB_LIST#3,PC_DESCRIPTION_VIEWPORT,1) branch(15,PC_TRADING_GOODS_LIST,out) "
        "AddBuyItemToListPC(PC_UI_INACTIVE_FRAME,15,0,PC_SUB_LIST#4,PC_DESCRIPTION_VIEWPORT,1) GetXString() texts.GetTextBySymbol('TEXT_GUI_MENU_BUY') GFIntToWideString(4) "
        "PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_CLOTHING_LIST') PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_WEAPONS_LIST') PC_TRADING_GOODS_LIST.FindChild('PC_TRADING_ITEMS_LIST') "
        "ConstructSubtitlesPC(PC_TRADING_GOODS_LIST,this+1b0,PC_UI_INACTIVE_FRAME) PC_TRADING_GOODS_LIST.FindChild('PC_GOLD_AMOUNT_TRADE_SCREEN') players.GetMainPlayer.PeekPControlledCreature() "
        "GFIntToWideString(700) PC_GOLD_AMOUNT_TRADE_SCREEN.SetValue('GFIntToWideString(700)',1,1) PC_TRADING_GOODS_LIST.ChangeState(5) {this+c=mem} {this+10=static} {this+14=static} shop.IsTitleShop() "
        "shop.IsTattooShop() shop.IsBarberShop() RefreshEntriesAmountsAndAvailabilitiesPC(PC_TRADING_GOODS_LIST,this+18c) PC_TRADE_BUY_TITLE.end(1) to sell: old entry=55*6; sell lists: old entry=old entry; "
        "buy lists: branch 2a=PC_SUB_LIST branch 1b=PC_SUB_LIST#2 branch 1a=PC_SUB_LIST#3 branch 0a=PC_SUB_LIST#4; wanted lists: old entry=old entry; buyable: branch 2a='Old title'*2 branch 1b='Old title'*2; "
        "sellable: old entry='Old'*6; wanted: old entry='Old'*6; sell entries: old entry=old entry; open: PC_TRADING_GOODS_LIST not in stock: 13 15", "" },
    { "special=1", "DeleteComponents() PC_TOP_LEVEL_BARBER_LIST.GetName() ConstructActualSpecialInventoryPC() to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old "
        "entry; wanted lists: old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell "
        "entries: old entry=old entry; ", "" },
};
CASES
