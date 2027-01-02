// Behaviour test of 0x0121A952, run on the object of the unit 0x005A04F7: BUY_SUBTITLE is made before main, as the second of the fourteen names of the unit
#define ROW "0121a952"
#define PASS "0121a952_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(1, "Buy_Subtitle"); }
