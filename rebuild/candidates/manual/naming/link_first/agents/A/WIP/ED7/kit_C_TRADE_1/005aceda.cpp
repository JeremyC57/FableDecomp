// Behaviour test of 0x005ACEDA, run on the object of the unit 0x005A04F7: the inventory of a shop opens: what each kind of shop deals in, and the screen for it
#define ROW "005aceda"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?ConstructActualInventoryPC@CTCInventoryTrade@@AAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=2;stock=1;children=1;kids=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0,1,0,0,1,0;GetHairCardDef=0,0,1,0;items=5;stock=3;children=0;kids=0;GetHighlightedItem=0", @LOG@ },
    { "IsBarberShop=1;items=5;stock=1;GetHairCardDef=0,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,1,0,0,1,1,0,1,1,0,1,0;GetTattooCardDef=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=1;IsTitleShop=0;items=5;stock=1;GetTattooCardDef=0,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,1,0,0,1,1,0,1,1,0,1,0;GetHairCardDef=0;IsInvalidCustomTattoo=0,1,0,1;sound=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=1;items=3;stock=0;ConstructSpecialShopListPC=0", @LOG@ },
    { "GetIsEnabled=0;GetInventoryShoppingValidity=0;GetHighlightedItem=-4", @LOG@ },
    { "GetIsEnabled=0;IsBarberShop=1;GetInventoryShoppingValidity=1;sound=0;GetHighlightedItem=1", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetHairCardDef=0,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,1,0,0,1,1,0,1,1,0,1,0;GetTattooCardDef=0;items=5;stock=3;children=0;kids=0", @LOG@ },
};
CASES
