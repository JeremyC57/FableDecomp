// Behaviour test of 0x0059D9AD, run on the object of the unit 0x005A04F7: the two categories of a trade are emptied
#define ROW "0059d9ad"
#define PASS "CP_59d9ad_OK"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "", "RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
    { "", "RemoveAllItemsFromCategory(12) RemoveAllItemsFromCategory(11) to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old entry; wanted lists: old "
        "entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell entries: old entry=old entry; ", "" },
};
CASES
