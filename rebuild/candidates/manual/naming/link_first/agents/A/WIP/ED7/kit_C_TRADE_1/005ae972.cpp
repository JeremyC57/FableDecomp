// Behaviour test of 0x005AE972, run on the object of the unit 0x005A04F7: the old components go, then the screen of what the hero can buy is made, for a normal or a special shop
#define ROW "005ae972"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?OpenActualBuyInventoryPC@CTCInventoryTrade@@QAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make(A_("special", 0) ? "PC_TOP_LEVEL_BARBER_LIST" : "PC_TOP_LEVEL_TRADE_LIST", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=0;stock=1;children=0;kids=0", @LOG@ },
    { "special=1", @LOG@ },
};
CASES
