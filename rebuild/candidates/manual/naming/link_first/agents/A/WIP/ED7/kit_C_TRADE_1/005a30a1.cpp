// Behaviour test of 0x005A30A1, run on the object of the unit 0x005A04F7: what the shop can sell: its stock and, in the shop of a tattooist, a barber or a seller of titles, the cards and titles that the hero has
#define ROW "005a30a1"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx, D to);
#pragma comment(linker, "/alternatename:@Subject@12=?InitialiseBuyableItems@CTCInventoryTrade@@QAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z")
static void Prepare(D self) { g_inside = true; Append(self + 0x140, 17); Append(self + 0x140, 18); Put3(self + 0x1a4, 5, 6, 0, false);  g_inside = false; }
static D Act(D self) { D out[3] = { 0, 0, 0 }; Pairs((D)out, g_items[(int)A_("before", 0)]); Subject(self, 0, (D)out); Put("=["); for (long* p = (long*)out[0]; p != (long*)out[1]; p += 2) Put(" %ld*%ld", p[0], p[1]); Put(" ] "); Give((void*)out[0]); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=0;stock=1", @LOG@ },
    { "IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=2;stock=3;GetMaxStock=1,0,1,0;IsBuyable=1,0,1,1,0;before=3", @LOG@ },
    { "IsTattooShop=1;GetTattooCardDef=1,0,1,1,0;GetHairCardDef=0;IsTitleShop=0;items=2;stock=3;GetMaxStock=0", @LOG@ },
    { "IsTattooShop=0;IsBarberShop=1;GetHairCardDef=0,1,1,0,1,0;GetTattooCardDef=1,0;IsTitleShop=0;items=5;stock=1", @LOG@ },
    { "IsTattooShop=0;IsBarberShop=0;IsTitleShop=1,0,1,1;items=2;stock=2", @LOG@ },
    { "IsTitleShop=1;GetTattooCardDef=0;GetHairCardDef=0;items=5;stock=0;IsBuyable=0", @LOG@ },
    { "IsTitleShop=1;GetTattooCardDef=0;GetHairCardDef=0;part:CHeroTitleDef=0;items=3;stock=3;IsBuyable=1", @LOG@ },
};
CASES
