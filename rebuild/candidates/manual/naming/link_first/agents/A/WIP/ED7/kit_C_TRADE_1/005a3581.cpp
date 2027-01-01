// Behaviour test of 0x005A3581, run on the object of the unit 0x005A04F7: the chosen item is bought: the shop sells it, the hero pays, the item goes into the inventory, and the lists are made anew
#define ROW "005a3581"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?BuyHighlightedItem@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;stock=1;GetItemInSlotWithIndex=31;GetCurrentSellPrice=250", @LOG@ },
    { "GetSelectedCategory=0", @LOG@ },
    { "GetItemInSlotWithIndex=0", @LOG@ },
    { "GetItemInSlotWithIndex=-2", @LOG@ },
    { "GetItemInSlotWithIndex=1;GetCurrentSellPrice=700;money=700;items=0;stock=0;GetHighlightedItem=3,4", @LOG@ },
    { "GetCurrentSellPrice=701;money=700", @LOG@ },
    { "IsSpaceInInventoryForItem=0;GetHighlightedItem=-1", @LOG@ },
    { "GetCurrentSellPrice=-9;money=-8;AddItemToInventory=0;items=0;stock=0", @LOG@ },
};
CASES
