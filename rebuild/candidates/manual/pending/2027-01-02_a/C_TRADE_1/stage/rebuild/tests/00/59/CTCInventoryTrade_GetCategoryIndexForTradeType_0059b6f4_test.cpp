// Behaviour test of 0x0059B6F4, run on the object of the unit 0x005A04F7: the category that stands for the kind of trade
#define ROW "0059b6f4"
#define PASS "0059b6f4_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?GetCategoryIndexForTradeType@CTCInventoryTrade@@QAEJXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { long r = 0; for (long k = -2; k < 15; ++k) { FIELD(self, 0x170, long) = k; r = (long)Subject(self, 0); Put("%ld=%ld ", k, r); } FIELD(self, 0x170, long) = 0; return (D)r; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "", "-2=-1 -1=-1 0=-1 1=-1 2=-1 3=-1 4=-1 5=-1 6=-1 7=-1 8=-1 9=-1 10=-1 11=0 12=1 13=-1 14=-1 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old "
        "entry; wanted lists: old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell "
        "entries: old entry=old entry; ", "" },
    { "", "-2=-1 -1=-1 0=-1 1=-1 2=-1 3=-1 4=-1 5=-1 6=-1 7=-1 8=-1 9=-1 10=-1 11=0 12=1 13=-1 14=-1 to buy: old entry=55*6; to sell: old entry=55*6; sell lists: old entry=old entry; buy lists: old entry=old "
        "entry; wanted lists: old entry=old entry; special: old entry=old entry; buyable: old entry='Old'*6; sellable: old entry='Old'*6; wanted: old entry='Old'*6; buy entries: old entry=old entry; sell "
        "entries: old entry=old entry; ", "" },
};
CASES
