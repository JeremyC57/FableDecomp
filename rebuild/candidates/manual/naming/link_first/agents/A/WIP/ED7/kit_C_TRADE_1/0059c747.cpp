// Behaviour test of 0x0059C747, run on the object of the unit 0x005A04F7: items are taken out of the category of the kind of trade
#define ROW "0059c747"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx, D item, D count);
#pragma comment(linker, "/alternatename:@Subject@16=?RemoveItemFromInventory@CTCInventoryTrade@@UAEXJJ@Z")
static void Prepare(D self) { FIELD(self, 0x170, long) = A_("kind", 12); }
static D Act(D self) { Subject(self, 0, A_("item", 31), A_("count", 3)); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "", @LOG@ },
    { "kind=11;item=5;count=-9", @LOG@ },
    { "kind=5", @LOG@ },
    { "kind=11;GetCategoryWithIndex=0", @LOG@ },
};
CASES
