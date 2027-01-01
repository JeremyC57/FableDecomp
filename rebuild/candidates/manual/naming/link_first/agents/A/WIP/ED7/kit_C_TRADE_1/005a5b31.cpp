// Behaviour test of 0x005A5B31, run on the object of the unit 0x005A04F7: the screen of the items that the shop wants: one list per branch, the counts behind the captions, descriptions, subtitles and the gold of the hero
#define ROW "005a5b31"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?ConstructActualWantedInventoryPC@CTCInventoryTrade@@AAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make("top list", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;wanted=2", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;wanted=5;children=2;kids=0;PC_GOLD_AMOUNT_TRADE_SCREEN=0", @LOG@ },
    { "IsBarberShop=1;IsTattooShop=0;IsTitleShop=0;wanted=0;money=-3", @LOG@ },
    { "IsTattooShop=1;IsTitleShop=0;wanted=1;children=0;kids=2", @LOG@ },
    { "IsTitleShop=1;wanted=3;children=1", @LOG@ },
};
CASES
