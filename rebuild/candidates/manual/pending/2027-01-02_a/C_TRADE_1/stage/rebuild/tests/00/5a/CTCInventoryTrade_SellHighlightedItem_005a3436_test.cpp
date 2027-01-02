// Behaviour test of 0x005A3436, run on the object of the unit 0x005A04F7: the chosen item is sold: the shop buys it, the hero gets its price, and the lists are made anew
#define ROW "005a3436"
#define PASS "005a3436_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?SellHighlightedItem@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;stock=1;GetItemInSlotWithIndex=31;GetCurrentBuyPrice=250", "{this+170=12} GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentBuyPrice(31,1) shop.BuyItem(31) players.GetMainPlayer.GetPControlledCreature() "
        "stats.AddMoney(250,1) RemoveItemFromInventory(31,1) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} {this+1a8=0} GetBuildingThing() shop.GetStockList() "
        "players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) "
        "def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) "
        "def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) GetTattooCardDef(12) GetHairCardDef(12) "
        "def12.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(112) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) "
        "def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) "
        "def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) "
        "def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,2) GetTattooCardDef(13) "
        "GetHairCardDef(13) shop.GetMaxStock(13) GetTattooCardDef(15) GetHairCardDef(15) shop.GetMaxStock(15) IsBuyable(16) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(16,0,-1,2) {this+168=4} "
        "InitialiseSellableItems() GetHighlightedItem() ResetInventoryAnim(7) GetHighlightedItem() SetNumberOfSelectedItemOwned(7) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old "
        "entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell "
        "entries: old entry=old entry;  not in stock: 13 15", "647 def111|647 def11|845 def114|845 def14|1043 def112|1043 def12|1241 def114|1241 def14|1439 def111|1439 def11|1637 def114|1637 def14|" },
    { "GetSelectedCategory=0;stock=0", "{this+170=12} GetSelectedCategory() RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} {this+1a8=0} GetBuildingThing() shop.GetStockList() "
        "players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) shop.IsTattooShop() {this+1a8=1} "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) shop.IsTattooShop() {this+1a8=2} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) "
        "GetTattooCardDef(12) shop.IsTattooShop() {this+1a8=3} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) shop.IsTattooShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) shop.IsTattooShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) "
        "shop.IsTattooShop() IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,1) IsBuyable(12) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(12,0,-1,1) IsBuyable(14) "
        "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(14,0,-1,1) {this+168=3} InitialiseSellableItems() GetHighlightedItem() ResetInventoryAnim(7) GetHighlightedItem() "
        "SetNumberOfSelectedItemOwned(7) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: 11=204 "
        "12=102 14=309; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "363 def11|488 def14|613 def12|725 def14|837 def11|949 def14|" },
    { "GetItemInSlotWithIndex=0;stock=1;GetTattooCardDef=0;GetHairCardDef=0;", "{this+170=12} GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} {this+1a8=0} GetBuildingThing() "
        "shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) "
        "GetHairCardDef(11) def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() {this+1a8=1} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) "
        "GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() {this+1a8=2} GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetTattooCardDef(12) GetHairCardDef(12) def12.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(112) shop.IsTitleShop() {this+1a8=3} "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() "
        "GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() "
        "IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,1) IsBuyable(12) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(12,0,-1,1) GetTattooCardDef(13) "
        "GetHairCardDef(13) shop.GetMaxStock(13) IsBuyable(14) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(14,0,-1,1) GetTattooCardDef(15) GetHairCardDef(15) shop.GetMaxStock(15) IsBuyable(16) "
        "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(16,0,-1,2) {this+168=5} InitialiseSellableItems() GetHighlightedItem() ResetInventoryAnim(7) GetHighlightedItem() "
        "SetNumberOfSelectedItemOwned(7) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: 11=204 "
        "12=102 14=309; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry;  not in stock: 13 15", "495 def111|495 def11|706 def114|706 def14|917 def112|917 def12|1115 def114|1115 def14|1313 def111|1313 def11|1511 def114|1511 def14|" },
    { "GetItemInSlotWithIndex=-2;stock=0;GetHighlightedItem=9,11,12", "{this+170=12} GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} {this+1a8=0} GetBuildingThing() "
        "shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) "
        "shop.IsTattooShop() {this+1a8=1} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) shop.IsTattooShop() {this+1a8=2} GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetTattooCardDef(12) shop.IsTattooShop() {this+1a8=3} GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) "
        "shop.IsTattooShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) shop.IsTattooShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) shop.IsTattooShop() IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,1) IsBuyable(12) "
        "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(12,0,-1,1) IsBuyable(14) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(14,0,-1,1) {this+168=3} InitialiseSellableItems() "
        "GetHighlightedItem() ResetInventoryAnim(9) GetHighlightedItem() SetNumberOfSelectedItemOwned(11) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old "
        "entry=old entry; wanted lists: old entry=old entry; special: 11=204 12=102 14=309; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old "
        "entry; sell entries: old entry=old entry; ", "409 def11|534 def14|659 def12|771 def14|883 def11|995 def14|" },
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;stock=3;GetItemInSlotWithIndex=1;GetCurrentBuyPrice=-5;GetHighlightedItem=3,4", "{this+170=12} GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentBuyPrice(1,1) shop.BuyItem(1) players.GetMainPlayer.GetPControlledCreature() "
        "stats.AddMoney(-5,1) RemoveItemFromInventory(1,1) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} {this+1a8=0} GetBuildingThing() shop.GetStockList() "
        "players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) "
        "def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) "
        "def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(12) GetTattooCardDef(12) GetHairCardDef(12) "
        "def12.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(112) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) "
        "def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) "
        "def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() GetDefinitionManager() GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) "
        "def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() IsBuyable(11) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,1) IsBuyable(12) "
        "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(12,0,-1,2) IsBuyable(13) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(13,0,-1,3) GetTattooCardDef(14) GetHairCardDef(14) "
        "shop.GetMaxStock(14) IsBuyable(15) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(15,0,-1,4) GetTattooCardDef(16) GetHairCardDef(16) shop.GetMaxStock(16) IsBuyable(17) "
        "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(17,0,-1,1) IsBuyable(18) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(18,0,-1,3) {this+168=14} InitialiseSellableItems() "
        "GetHighlightedItem() ResetInventoryAnim(3) GetHighlightedItem() SetNumberOfSelectedItemOwned(4) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old "
        "entry=old entry; wanted lists: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry;  not in stock: 14 16", "643 def111|643 def11|841 def114|841 def14|1039 def112|1039 def12|1237 def114|1237 def14|1435 def111|1435 def11|1633 def114|1633 def14|" },
};
CASES
