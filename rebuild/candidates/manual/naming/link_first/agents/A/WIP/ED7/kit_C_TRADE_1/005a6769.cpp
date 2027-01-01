// Behaviour test of 0x005A6769, run on the object of the unit 0x005A04F7: the list of a normal shop at the top: how much there is to sell, to buy and wanted
#define ROW "005a6769"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D buy, D sell);
#pragma comment(linker, "/alternatename:@Subject@16=?ConstructNormalShopListPC@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@ABV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@0@Z")
static void Prepare(D self) { g_inside = true; if (!A_("none", 0)) Append(self + 0x140, 17); g_inside = false; }
static D Act(D self) { D buy[3] = { 0, 0, 0 }, sell[3] = { 0, 0, 0 }; Pairs((D)buy, g_items[(int)A_("buy", 5)]); Pairs((D)sell, g_items[(int)A_("sell", 4)]); D r = Subject(self, 0, (D)buy, (D)sell); Give((void*)buy[0]); Give((void*)sell[0]); return r; }
static void After(D r) { Put("=%s ", Find(r) ? Find(r)->name : "?"); }
static const Case g_cases[] = {
    { "AlreadyHaveSpecial=0", @LOG@ },
    { "IsValidStockItem=1,0,1;IsItemAffordable=1,1,0,1;IsSpaceInInventoryForItem=1,0,0,1;IsSpecialCase=1,0;AlreadyHaveSpecial=0,0,0,1,0;wanted=5", @LOG@ },
    { "buy=0;sell=0;none=1;wanted=0", @LOG@ },
    { "buy=0;sell=0;wanted=1", @LOG@ },
    { "buy=3;sell=2;type=1;AlreadyHaveSpecial=0;wanted=3", @LOG@ },
    { "buy=6;sell=6;AlreadyHaveSpecial=0;wanted=0", @LOG@ },
    { "buy=8;sell=8;AlreadyHaveSpecial=0;wanted=0", @LOG@ },
};
CASES
