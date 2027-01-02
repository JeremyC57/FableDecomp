// Behaviour test of 0x01228F2F, run on the object of the unit 0x005A04F7: BUY_SUBTITLE is ended at exit by the function that its start-up function registers
#define ROW "01228f2f"
#define PASS "AUTO_TINY_01228f2f_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Ends(1, "Buy_Subtitle"); }
