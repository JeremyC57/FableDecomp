// Behaviour test of 0x0059C6B0, run on the object of the unit 0x005A04F7: an item goes into the category of the kind of trade
#define ROW "0059c6b0"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D item, D count);
#pragma comment(linker, "/alternatename:@Subject@16=?AddItemOfTypeToInventory@CTCInventoryTrade@@AAE_NJJ@Z")
static void Prepare(D self) { FIELD(self, 0x170, long) = A_("kind", 12); }
static D Act(D self) { return Subject(self, 0, A_("item", 31), A_("count", 3)) & 255; }
static void After(D r) { Put("=%ld ", (long)r); }
static const Case g_cases[] = {
    { "", @LOG@ },
    { "kind=11;AddItem=0;item=-1;count=0", @LOG@ },
    { "kind=5", @LOG@ },
    { "kind=11;GetCategoryWithIndex=0", @LOG@ },
};
CASES
