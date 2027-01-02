// Behaviour test of 0x0059C6B0, run on the object of the unit 0x005A04F7: an item goes into the category of the kind of trade
#define ROW "0059c6b0"
#define PASS "0059c6b0_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D item, D count);
#pragma comment(linker, "/alternatename:@Subject@16=?AddItemOfTypeToInventory@CTCInventoryTrade@@AAE_NJJ@Z")
static void Prepare(D self) { FIELD(self, 0x170, long) = A_("kind", 12); }
static D Act(D self) { return Subject(self, 0, A_("item", 31), A_("count", 3)) & 255; }
static void After(D r) { Put("=%ld ", (long)r); }
static const Case g_cases[] = {
    { "", "GetCategoryWithIndex(1) GetCategoryWithIndex(1).AddItem(31,0,-1,3) =1 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: "
        "old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; ", "" },
    { "kind=11;AddItem=0;item=-1;count=0", "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(-1,0,-1,0) =0 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: "
        "old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; ", "" },
    { "kind=5", "GetCategoryWithIndex(-1) GetCategoryWithIndex(-1).AddItem(31,0,-1,3) =1 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: "
        "old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; ", "" },
    { "kind=11;GetCategoryWithIndex=0", "GetCategoryWithIndex(0) =0 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: old entry=old "
        "entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
};
CASES
