// Behaviour test of 0x005A3436, run on the object of the unit 0x005A04F7: the chosen item is sold: the shop buys it, the hero gets its price, and the lists are made anew
#define ROW "005a3436"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?SellHighlightedItem@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;stock=1;GetItemInSlotWithIndex=31;GetCurrentBuyPrice=250", @LOG@ },
    { "GetSelectedCategory=0;stock=0", @LOG@ },
    { "GetItemInSlotWithIndex=0;stock=1;GetTattooCardDef=0;GetHairCardDef=0;", @LOG@ },
    { "GetItemInSlotWithIndex=-2;stock=0;GetHighlightedItem=9,11,12", @LOG@ },
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;stock=3;GetItemInSlotWithIndex=1;GetCurrentBuyPrice=-5;GetHighlightedItem=3,4", @LOG@ },
};
CASES
