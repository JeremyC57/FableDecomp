// Behaviour test of 0x0121A9C6, run on the object of the unit 0x005A04F7: CLOTHES_SUBTITLE is made before main, as the sixth of the fourteen names of the unit
#define ROW "0121a9c6"
#define PASS "0121a9c6_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(5, "Clothes_Subtitle"); }
