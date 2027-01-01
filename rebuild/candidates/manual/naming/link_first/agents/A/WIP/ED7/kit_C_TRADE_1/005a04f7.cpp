// Behaviour test of 0x005A04F7, run on the object of the unit 0x005A04F7: the trading screen: the lists of what to sell, to buy and wanted, the counts behind the captions, descriptions, subtitles, the gold and the title
#define ROW "005a04f7"
#define PASS "@PASS@"
#define QUIET "GetDefGlobalIndexFromName,GetDefinitionManager"   // 0x0059B79A: its own test
#include "../tests/00/5a/CTCInventoryTradeFixture.h"
extern "C" D __fastcall Subject(D self, D edx, D buy, D sell);
#pragma comment(linker, "/alternatename:@Subject@16=?ConstructNormalShopList@CTCInventoryTrade@@QAEPAVCComponent@NUISystem@@ABV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@0@Z")
static void Prepare(D self) { g_inside = true; if (!A_("none", 0)) { Append(self + 0x140, 17); Append(self + 0x140, 18); Append(self + 0x140, 19); } g_inside = false; }
static D Act(D self) { D buy[3] = { 0, 0, 0 }, sell[3] = { 0, 0, 0 }; Pairs((D)buy, g_items[(int)A_("buy", 2)]); Pairs((D)sell, g_items[(int)A_("sell", 4)]); D r = Subject(self, 0, (D)buy, (D)sell); Give((void*)buy[0]); Give((void*)sell[0]); return r; }
static void After(D r) { Put("=%s ", Find(r) ? Find(r)->name : "?"); }
static const Case g_cases[] = {
    { "children=4", @LOG@ },
    { "buy=7;sell=7;none=1;wanted=2;children=0;kids=0", @LOG@ },
    { "buy=8;sell=8;none=1;wanted=0;children=0;kids=0", @LOG@ },
    { "buy=6;sell=6;wanted=0;children=1;kids=0;GetInventoryCategory=3,4,5,6,7,3,4,5,6,7", @LOG@ },
    { "buy=5;sell=5;AddBuyItemToList=1,0,1,1,0,1;AddSellItemToList=0,1,0,1;wanted=5;children=2;kids=0;GetName=0", @LOG@ },
    { "buy=0;sell=0;none=1;wanted=0;children=1;UI_GOLD_AMOUNT_TRADE_SCREEN=0;UI_TRADING_MENU_SCREEN=0", @LOG@ },
    { "buy=0;sell=1;wanted=1;children=0;kids=2;EntryExists=0;GetName=4", @LOG@ },
    { "buy=1;sell=0;none=1;children=0;kids=0;GetTextInfo=0;GetName=4", @LOG@ },
    { "sell=0;buy=0;children=0;kids=0;GetPTextEntry=0;GetName=4", @LOG@ },
};
CASES
