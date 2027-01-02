// Behaviour test of 0x0121AAAE, run on the object of the unit 0x005A04F7: CATEGORY_CHILD_SELL_LIST_STRING is made before main, as the last of the fourteen names of the unit
#define ROW "0121aaae"
#define PASS "0121aaae_TEST PASS"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
#pragma comment(linker, "/include:?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ")   // a function of the unit: without the unit this test does not link
static void Row() { Starts(13, "Category_Child_Sell_List"); }
