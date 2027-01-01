// Behaviour test of 0x005A94BD, run on the object of the unit 0x005A04F7: the inventory of a shop opens on the screen for the pad: what each kind of shop deals in, and the screen for it
#define ROW "005a94bd"
#define PASS "@PASS@"
#define QUIET "GetDefGlobalIndexFromName"   // 0x0059B79A: its own test
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?OpenInventory@CTCInventoryTrade@@UAEXXZ")
static void Prepare(D self) { (void)self; }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0;GetHairCardDef=0;items=2;stock=1;wanted=1;children=1;kids=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=0;GetTattooCardDef=0,1,0,0,1,0;GetHairCardDef=0,0,1,0;items=5;stock=3;wanted=0;children=0;kids=0;GetHighlightedItem=0;IsInventoryScreen=0;GetScreenType=23", @LOG@ },
    { "IsBarberShop=1;items=5;stock=1;GetHairCardDef=0,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,1,0,0,1,1,0,1,1,0,1,0;GetTattooCardDef=0;GetInventoryShoppingValidity=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=1;IsTitleShop=0;items=5;stock=1;GetTattooCardDef=0,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,1,0,0,1,1,0,1,1,0,1,0;GetHairCardDef=0;sound=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0;IsTitleShop=1;items=3;stock=0;ConstructSpecialShopList=0;IsInventoryScreen=0", @LOG@ },
    { "GetIsEnabled=0;GetInventoryShoppingValidity=0;GetHighlightedItem=-4", @LOG@ },
    { "GetIsEnabled=0;IsBarberShop=1;IsInventoryScreen=0;sound=0;GetHighlightedItem=1", @LOG@ },
    { "IsBarberShop=0,0,0,0,1;IsTattooShop=0;IsTitleShop=0;items=0;stock=0;wanted=0;none=1;children=0;kids=0", @LOG@ },
    { "IsBarberShop=0;IsTattooShop=0,0,1;IsTitleShop=0;items=0;stock=0;wanted=0;children=0;kids=0", @LOG@ },
};
CASES
