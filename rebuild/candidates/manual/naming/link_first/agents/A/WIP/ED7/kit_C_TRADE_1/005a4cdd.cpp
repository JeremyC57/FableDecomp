// Behaviour test of 0x005A4CDD, run on the object of the unit 0x005A04F7: the screen of the items that the hero can sell: cards of the barber and the tattooist are left out, one list per branch, the counts behind the captions, descriptions, subtitles and the gold
#define ROW "005a4cdd"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?ConstructActualSellInventoryPC@CTCInventoryTrade@@AAEXXZ")
static void Prepare(D self) { FIELD(self, 0x220, D) = (D)Make("top list", 0x400, t_CList)->at; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=2;stock=1", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0,1,0;GetHairCardDef=0,0,1,0;items=5;stock=3;AddSellItemToListPC=1,0,1,1,0,1;children=2;kids=0;PC_GOLD_AMOUNT_TRADE_SCREEN=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=0;stock=0;children=1", @LOG@ },
    { "IsBarberShop=1;GetTattooCardDef=0;GetHairCardDef=0;stock=2;money=0;children=3", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=1;GetTattooCardDef=0;GetHairCardDef=0;stock=1;children=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=6;stock=3;children=0;kids=2", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=7;stock=0;children=0;kids=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=8;stock=0;children=0;kids=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=1;items=3;stock=3;children=0;kids=2", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=1;GetTattooCardDef=0;GetHairCardDef=0;stock=1;children=0", @LOG@ },
};
CASES
