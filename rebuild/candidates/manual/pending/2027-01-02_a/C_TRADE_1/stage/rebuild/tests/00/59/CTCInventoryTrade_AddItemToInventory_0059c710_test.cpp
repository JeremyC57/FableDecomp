// Behaviour test of 0x0059C710, run on the object of the unit 0x005A04F7: items of a kind go into the category of the kind of trade
#define ROW "0059c710"
#define PASS "0059c710_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D item, D count, D chosen, D quick, D price, D silent);
#pragma comment(linker, "/alternatename:@Subject@32=?AddItemToInventory@CTCInventoryTrade@@UAE_NJJ_N0J0@Z")
static void Prepare(D self) { FIELD(self, 0x170, long) = A_("kind", 12); }
static D Act(D self) { return Subject(self, 0, A_("item", 31), A_("count", 3), A_("chosen", 1), 0, A_("price", 40), 1) & 255; }
static void After(D r) { Put("=%ld ", (long)r); }
static const Case g_cases[] = {
    { "", "GetCategoryWithIndex(1) GetCategoryWithIndex(1).AddItem(31,1,40,3) =1 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: "
        "old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; ", "" },
    { "kind=11;AddItem=0;chosen=0;price=-1;item=5;count=9", "GetCategoryWithIndex(0) GetCategoryWithIndex(0).AddItem(5,0,-1,9) =0 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: "
        "old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; ", "" },
    { "kind=5", "GetCategoryWithIndex(-1) GetCategoryWithIndex(-1).AddItem(31,1,40,3) =1 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: "
        "old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old "
        "entry; ", "" },
    { "kind=11;GetCategoryWithIndex=0", "GetCategoryWithIndex(0) =0 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old entry=old entry; special: old entry=old "
        "entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
};
CASES
