// Behaviour test of 0x0121A9A9, run on the object of the unit 0x005A04F7: WEAPONS_SUBTITLE is made before main, as the fifth of the fourteen names of the unit
#define ROW "0121a9a9"
#define PASS "@PASS@"
#include "../tests/00/5a/CTCInventoryTradeNames.h"
static void Row() { Starts(4, "Weapons_Subtitle"); }
