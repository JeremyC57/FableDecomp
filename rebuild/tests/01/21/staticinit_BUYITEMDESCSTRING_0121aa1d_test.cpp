// Behaviour test of 0x0121AA1D, run on the object of the unit 0x005A04F7: BUY_ITEM_DESC_STRING is made before main, as the ninth of the fourteen names of the unit
#define ROW "0121aa1d"
#define PASS "0121aa1d_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(8, "Buy_Item_Desc"); }
