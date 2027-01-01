// Behaviour test of 0x005A3734, run on the object of the unit 0x005A04F7: the numbers of what the hero can buy are counted again: what is sold out, too dear or has no room does not count
#define ROW "005a3734"
#define PASS "@PASS@"
#define QUIET "GetDefGlobalIndexFromName,GetDefinitionManager"   // 0x0059B79A: its own test
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx);
#pragma comment(linker, "/alternatename:@Subject@8=?RefreshBuyPossibilityNumbers@CTCInventoryTrade@@AAEXXZ")
static D Entry(const char* name) { Object* o = Named(name); return (D)(o ? o : Make(name, 0x400, t_CComponent))->at; }
// "ab" and counts: the entries a and b of a list stand for items 11, 12 .. with these counts.
static void List(D self, int at, const char* kind, const char* counts) { for (int i = 0; counts[i]; ++i) { char b[40]; sprintf(b, "%s %c", kind, 'a' + i); Put3(self + at, Entry(b), 12 + 3 * i, counts[i] - '0', false); } }
static const char* const g_counts[] = { "", "2", "3051", "10", "0", "41" };
static void Screen(D self) { D* v = (D*)Take(4); v[0] = (D)Make("the screen", 0x400, t_CComponent)->at; FIELD(self, 0xc, D) = (D)v; FIELD(self, 0x10, D) = FIELD(self, 0x14, D) = (D)(v + 1); }
static void Prepare(D self) { Screen(self); List(self, 0x144, "entry", g_counts[(int)A_("list", 2)]); if (A_("known", 1)) { Put3(self + 0x1b0, Entry("UI_TRADING_MENU_MELEE_ENTRY"), Word("Melee"), 9, true); Put3(self + 0x1b0, Entry("another branch"), Word("Other"), 8, true); } NewText(self + 0x1fc, "Cards"); }
static D Act(D self) { Subject(self, 0); return 0; }
static void After(D r) { EndText(Named("this") ? (D)Named("this")->at + 0x1fc : 0); FIELD(Named("this")->at, 0x1fc, D) = 0; (void)r; }
static const Case g_cases[] = {
    { "old=0;IsSpecialCase=0", @LOG@ },
    { "old=0;IsSpecialCase=0;known=0;GetCurrentSellPrice=700,701,1", @LOG@ },
    { "old=0;IsSpecialCase=1,1,0;AlreadyHaveSpecial=0;IsSpaceInInventoryForItem=0", @LOG@ },
    { "old=0;IsSpecialCase=1;AlreadyHaveSpecial=1,0;IsSpaceInInventoryForItem=0;UI_TRADING_MENU_BUY_ENTRY=0;known=0", @LOG@ },
    { "old=0;IsSpecialCase=0;IsSpaceInInventoryForItem=0;list=5", @LOG@ },
    { "old=0;list=0;known=0;UI_TRADING_MENU_BUY_ENTRY=0", @LOG@ },
    { "old=0;IsSpecialCase=0;list=5;GetInventoryCategory=11;FindFirstChildOfType=1;known=0", @LOG@ },
};
CASES
