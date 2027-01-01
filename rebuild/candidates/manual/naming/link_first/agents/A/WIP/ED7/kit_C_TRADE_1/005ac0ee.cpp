// Behaviour test of 0x005AC0EE, run on the object of the unit 0x005A04F7: the old components go, then the screen of what the hero can sell is made
#define ROW "005ac0ee"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?OpenActualSellInventoryPC@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make("top list", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=1;stock=0;children=0;kids=0;GetTattooCardDef=0;GetHairCardDef=0;", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;items=1;stock=1;children=0;kids=1;GetTattooCardDef=0;GetHairCardDef=0;", @LOG@ },
};
CASES
