// Behaviour test of 0x005A3581, run on the object of the unit 0x005A04F7: the chosen item is bought: the shop sells it, the hero pays, the item goes into the inventory, and the lists are made anew
#define ROW "005a3581"
#define PASS "005a3581_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?BuyHighlightedItem@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;stock=1;GetItemInSlotWithIndex=31;GetCurrentSellPrice=250", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentSellPrice(31,1) players.GetMainPlayer.GetPControlledCreature() GetInventoryType(31) "
        "inventory.IsSpaceInInventoryForItem(31) shop.SellItem(31) stats.AddMoney(-250,1) inventory.AddItemToInventory(31,1,0,1,250,0) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) "
        "{this+170=11} {this+1a8=0} GetBuildingThing() shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(12) GetTattooCardDef(12) GetHairCardDef(12) def12.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(112) shop.IsTitleShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(11) GetTattooCardDef(11) GetHairCardDef(11) def11.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(111) shop.IsTitleShop() GetDefinitionManager() "
        "GetDefinitionManager.GetPDefFromGlobalIndex(14) GetTattooCardDef(14) GetHairCardDef(14) def14.Part('CHeroTitleDef') definitions.GetPDefFromGlobalIndex(114) shop.IsTitleShop() IsBuyable(11) "
        "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(11,0,-1,2) GetTattooCardDef(13) GetHairCardDef(13) shop.GetMaxStock(13) GetTattooCardDef(15) GetHairCardDef(15) shop.GetMaxStock(15) "
        "IsBuyable(16) GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(16,0,-1,2) {this+168=4} InitialiseSellableItems() GetHighlightedItem() ResetInventoryAnim(7) GetHighlightedItem() "
        "SetNumberOfSelectedItemOwned(7) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; buyable: old "
        "entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry;  not in stock: 13 15", "712 def111|712 def11|910 def114|910 def14|1108 def112|1108 def12|1306 def114|1306 def14|1504 def111|1504 def11|1702 def114|1702 def14|" },
    { "GetSelectedCategory=0", "GetSelectedCategory() to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: old entry=old "
        "entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "GetItemInSlotWithIndex=0", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "GetItemInSlotWithIndex=-2", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "GetItemInSlotWithIndex=1;GetCurrentSellPrice=700;money=700;items=0;stock=0;GetHighlightedItem=3,4", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentSellPrice(1,1) players.GetMainPlayer.GetPControlledCreature() GetInventoryType(1) "
        "inventory.IsSpaceInInventoryForItem(1) shop.SellItem(1) stats.AddMoney(-700,1) inventory.AddItemToInventory(1,1,0,1,700,0) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} "
        "{this+1a8=0} GetBuildingThing() shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) {this+168=0} InitialiseSellableItems() GetHighlightedItem() "
        "ResetInventoryAnim(3) GetHighlightedItem() SetNumberOfSelectedItemOwned(4) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted "
        "lists: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "GetCurrentSellPrice=701;money=700", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentSellPrice(7,1) players.GetMainPlayer.GetPControlledCreature() to buy: old entry=55*6; to sell: "
        "old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old "
        "entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "IsSpaceInInventoryForItem=0;GetHighlightedItem=-1", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentSellPrice(7,1) players.GetMainPlayer.GetPControlledCreature() GetInventoryType(7) "
        "inventory.IsSpaceInInventoryForItem(7) GetHighlightedItem() SetNumberOfSelectedItemOwned(-1) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old "
        "entry; wanted lists: old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell "
        "entries: old entry=old entry; ", "" },
    { "GetCurrentSellPrice=-9;money=-8;AddItemToInventory=0;items=0;stock=0", "GetSelectedCategory() GetSelectedCategory.GetItemInSlotWithIndex(5) GetBuildingThing() shop.GetCurrentSellPrice(7,1) players.GetMainPlayer.GetPControlledCreature() GetInventoryType(7) "
        "inventory.IsSpaceInInventoryForItem(7) shop.SellItem(7) stats.AddMoney(9,1) inventory.AddItemToInventory(7,1,0,1,-9,0) RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) {this+170=11} "
        "{this+1a8=0} GetBuildingThing() shop.GetStockList() players.GetMainPlayer.PeekPControlledCreature() inventory.GetAllItems([]) {this+168=0} InitialiseSellableItems() GetHighlightedItem() "
        "ResetInventoryAnim(7) GetHighlightedItem() SetNumberOfSelectedItemOwned(7) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted "
        "lists: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
};
CASES
