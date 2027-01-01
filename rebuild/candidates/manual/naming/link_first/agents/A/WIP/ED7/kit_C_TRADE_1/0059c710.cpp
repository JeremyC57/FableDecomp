// Behaviour test of 0x0059C710, run on the object of the unit 0x005A04F7: items of a kind go into the category of the kind of trade
#define ROW "0059c710"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D item, D count, D chosen, D quick, D price, D silent);
#pragma comment(linker, "/alternatename:@Subject@32=?AddItemToInventory@CTCInventoryTrade@@UAE_NJJ_N0J0@Z")
static void Prepare(D self) { FIELD(self, 0x170, long) = A_("kind", 12); }
static D Act(D self) { return Subject(self, 0, A_("item", 31), A_("count", 3), A_("chosen", 1), 0, A_("price", 40), 1) & 255; }
static void After(D r) { Put("=%ld ", (long)r); }
static const Case g_cases[] = {
    { "", @LOG@ },
    { "kind=11;AddItem=0;chosen=0;price=-1;item=5;count=9", @LOG@ },
    { "kind=5", @LOG@ },
    { "kind=11;GetCategoryWithIndex=0", @LOG@ },
};
CASES
