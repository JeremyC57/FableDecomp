// Behaviour test of 0x0059B79A, run on the object of the unit 0x005A04F7: the entry of the trading menu for an item, and its kind: clothing, weapons or items
#define ROW "0059b79a"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D item, D menu, D kind);
#pragma comment(linker, "/alternatename:@Subject@20=?GetMenuBranchFromDefIndex@CTCInventoryTrade@@AAEPAVCComponent@NUISystem@@JPAV23@AAW4EItem_Menu_Type@1@@Z")
static void Prepare(D) { *(void***)Named("hero")->at = t_CComponent; strcpy(Named("hero")->name, "the menu"); }
static D Act(D self) { D r = 0; for (D item = A_("from", 11); item <= (D)A_("to", 25); ++item) { D out[2] = { 77, 78 }; r = Subject(self, 0, item, (D)Named("the menu")->at, (D)out); Put("item %ld: %s, kind %ld; ", item, Find(r)->name, (long)out[0]); CHECK(out[1] == 78); } return r; }
static void After(D r) { Put("=%s ", Find(r)->name); }
static const Case g_cases[] = {
    { "", @LOG@ },
    { "from=11;to=11;GetUIInventoryCategory=5,1,5,5,2,3", @LOG@ },
    { "from=14;to=14;GetDefGlobalIndexFromName=3,4,5,6,7,4,9,10,11,4,4,4", @LOG@ },
    { "from=21;to=22;GetUIInventoryCategory=-1,-1,-1,3", @LOG@ },
};
CASES
