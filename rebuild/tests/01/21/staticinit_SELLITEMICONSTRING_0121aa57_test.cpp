// Behaviour test of 0x0121AA57, run on the object of the unit 0x005A04F7: SELL_ITEM_ICON_STRING is made before main, as the eleventh of the fourteen names of the unit
#define ROW "0121aa57"
#define PASS "0121aa57_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(10, "Sell_Item_Icon"); }
