// Behaviour test of 0x01228FA7, run on the object of the unit 0x005A04F7: CATEGORY_CHILD_SELL_LIST_STRING is ended at exit by the function that its start-up function registers
#define ROW "01228fa7"
#define PASS "AUTO_TINY_01228fa7_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Ends(13, "Category_Child_Sell_List"); }
