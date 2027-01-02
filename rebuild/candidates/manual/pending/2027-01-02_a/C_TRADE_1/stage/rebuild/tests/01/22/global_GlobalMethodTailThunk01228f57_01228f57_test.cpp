// Behaviour test of 0x01228F57, run on the object of the unit 0x005A04F7: CLOTHES_SUBTITLE is ended at exit by the function that its start-up function registers
#define ROW "01228f57"
#define PASS "AUTO_TINY_01228f57_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Ends(5, "Clothes_Subtitle"); }
