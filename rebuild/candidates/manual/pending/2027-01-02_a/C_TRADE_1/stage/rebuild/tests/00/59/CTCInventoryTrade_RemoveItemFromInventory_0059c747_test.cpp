// Behaviour test of 0x0059C747, run on the object of the unit 0x005A04F7: items are taken out of the category of the kind of trade
#define ROW "0059c747"
#define PASS "0059c747_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx, D item, D count);
#pragma comment(linker, "/alternatename:@Subject@16=?RemoveItemFromInventory@CTCInventoryTrade@@UAEXJJ@Z")
static void Prepare(D self) { FIELD(self, 0x170, long) = A_("kind", 12); }
static D Act(D self) { Subject(self, 0, A_("item", 31), A_("count", 3)); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "", "GetCategoryWithIndex(1) GetCategoryWithIndex(1).RemoveItem(31,3) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "kind=11;item=5;count=-9", "GetCategoryWithIndex(0) GetCategoryWithIndex(0).RemoveItem(5,-9) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "kind=5", "GetCategoryWithIndex(-1) GetCategoryWithIndex(-1).RemoveItem(31,3) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "kind=11;GetCategoryWithIndex=0", "GetCategoryWithIndex(0) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: old entry=old "
        "entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
};
CASES
