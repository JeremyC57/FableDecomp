// Behaviour test of 0x0121AA00, run on the object of the unit 0x005A04F7: SELL_ITEM_DESC_STRING is made before main, as the eighth of the fourteen names of the unit
#define ROW "0121aa00"
#define PASS "0121aa00_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(7, "Sell_Item_Desc"); }
