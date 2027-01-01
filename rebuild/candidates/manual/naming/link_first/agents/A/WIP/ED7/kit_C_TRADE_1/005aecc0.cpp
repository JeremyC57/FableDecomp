// Behaviour test of 0x005AECC0, run on the object of the unit 0x005A04F7: an item is sold: the entry loses it, the captions and totals go down, the hero gets the price, and the list of what can be bought grows
#define ROW "005aecc0"
#define PASS "@PASS@"
#define QUIET "GetDefGlobalIndexFromName,GetDefinitionManager"   // 0x0059B79A: its own test
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" void __fastcall Subject(D self, D edx, D item, D count);
#pragma comment(linker, "/alternatename:@Subject@16=?SellItem@CTCInventoryTrade@@QAEXPAVCComponent@NUISystem@@J@Z")
static D Entry(const char* name) { Object* o = Named(name); return (D)(o ? o : Make(name, 0x400, t_CComponent))->at; }
// "ab" and counts: the entries a and b of a list stand for items 11, 12 .. with these counts.
static void List(D self, int at, const char* kind, const char* counts) { for (int i = 0; counts[i]; ++i) { char b[40]; sprintf(b, "%s %c", kind, 'a' + i); Put3(self + at, Entry(b), 12 + 3 * i, counts[i] - '0', false); } }
static const char* const g_counts[] = { "", "2", "3051", "10", "0", "41" };
static void Screen(D self) { D* v = (D*)Take(4); v[0] = (D)Make("the screen", 0x400, t_CComponent)->at; FIELD(self, 0xc, D) = (D)v; FIELD(self, 0x10, D) = FIELD(self, 0x14, D) = (D)(v + 1); }
static void Prepare(D self) { Screen(self); List(self, 0x150, "entry", "4"); D x = Entry("entry a"); *(long*)(Found(self + 0x150, x) + 20) = A_("item", 12); *(long*)(Found(self + 0x150, x) + 24) = A_("had", 5); List(self, 0x144, "good", g_counts[(int)A_("list", 2)]); D b = Entry(A_("branch", 0) ? "UI_TRADING_MENU_HEAD_ENTRY" : "UI_TRADING_MENU_MELEE_ENTRY"); Put3(self + 0x1bc, b, Word("Old"), A_("in branch", 9), true); Put3(self + 0x180, b, (D)Make("list of the branch", 0x400, t_CList)->at, 0, false); if (A_("listed", 0)) Put3(self + 0x18c, Entry(A_("listed", 0) == 2 ? "UI_TRADING_MENU_RANGED_ENTRY" : "bought"), (D)Make("bought list", 0x400, t_CList)->at, 0, false);  }
static D Act(D self) { Subject(self, 0, Entry("entry a"), A_("count", 2)); return 0; }
static void After(D r) { (void)r; }
static const Case g_cases[] = {
    { "old=0;IsSpecialCase=1,0,0,0;UI_LIST_BUY_ACTIONS=0,1,0", @LOG@ },
    { "old=0;had=2;in branch=2;item=14;branch=1;list=5;IsSpecialCase=0;UI_LIST_BUY_ACTIONS=0", @LOG@ },
    { "old=0;had=2;in branch=3;list=4;IsSpecialCase=0", @LOG@ },
    { "old=0;had=3;count=1;in branch=1;UI_SELECTION_ARROW_RIGHT=0;list=0;UI_GOLD_AMOUNT_TRADE_SCREEN=0;IsSpecialCase=0", @LOG@ },
    { "old=0;had=2;in branch=1;UI_SELECTION_ARROW_RIGHT=0;list=3;IsSpecialCase=0;IsSpaceInInventoryForItem=0;UI_LIST_BUY_ACTIONS=0;item=12", @LOG@ },
    { "old=0;GetCurrentSellPrice=700,701,700;money=700;IsSpecialCase=0;UI_LIST_BUY_ACTIONS=0;listed=1;item=13", @LOG@ },
    { "old=0;IsSpecialCase=0;UI_LIST_BUY_ACTIONS=0;listed=2;item=13", @LOG@ },
    { "old=0;IsSpecialCase=0;UI_LIST_BUY_ACTIONS=0;item=24;list=4", @LOG@ },
};
CASES
