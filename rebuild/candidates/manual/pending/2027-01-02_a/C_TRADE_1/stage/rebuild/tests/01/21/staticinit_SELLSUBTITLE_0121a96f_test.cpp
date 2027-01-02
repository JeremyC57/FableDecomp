// Behaviour test of 0x0121A96F, run on the object of the unit 0x005A04F7: SELL_SUBTITLE is made before main, as the third of the fourteen names of the unit
#define ROW "0121a96f"
#define PASS "0121a96f_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(2, "Sell_Subtitle"); }
