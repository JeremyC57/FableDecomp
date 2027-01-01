// Behaviour test of 0x0059B6F4, run on the object of the unit 0x005A04F7: the category that stands for the kind of trade
#define ROW "0059b6f4"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?GetCategoryIndexForTradeType@CTCInventoryTrade@@QAEJXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { long r = 0; for (long k = -2; k < 15; ++k) { FIELD(self, 0x170, long) = k; r = (long)Subject(self, 0); Put("%ld=%ld ", k, r); } FIELD(self, 0x170, long) = 0; return (D)r; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "", @LOG@ },
    { "", @LOG@ },
};
CASES
