// Behaviour test of 0x0121AA3A, run on the object of the unit 0x005A04F7: WANTED_ITEM_DESC_STRING is made before main, as the tenth of the fourteen names of the unit
#define ROW "0121aa3a"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
static void Row() { Starts(9, "Wanted_Item_Desc"); }
