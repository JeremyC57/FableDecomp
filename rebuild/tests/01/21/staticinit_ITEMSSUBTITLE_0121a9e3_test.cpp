// Behaviour test of 0x0121A9E3, run on the object of the unit 0x005A04F7: ITEMS_SUBTITLE is made before main, as the seventh of the fourteen names of the unit
#define ROW "0121a9e3"
#define PASS "0121a9e3_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(6, "Items_Subtitle"); }
