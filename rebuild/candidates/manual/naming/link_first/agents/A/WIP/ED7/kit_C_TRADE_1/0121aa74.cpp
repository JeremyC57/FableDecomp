// Behaviour test of 0x0121AA74, run on the object of the unit 0x005A04F7: BUY_ITEM_ICON_STRING is made before main, as the twelfth of the fourteen names of the unit
#define ROW "0121aa74"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
static void Row() { Starts(11, "Buy_Item_Icon"); }
