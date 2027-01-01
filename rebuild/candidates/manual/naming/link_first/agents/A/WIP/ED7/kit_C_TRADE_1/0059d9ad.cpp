// Behaviour test of 0x0059D9AD, run on the object of the unit 0x005A04F7: the two categories of a trade are emptied
#define ROW "0059d9ad"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "", @LOG@ },
    { "", @LOG@ },
};
CASES
