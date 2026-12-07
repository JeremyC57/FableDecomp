// CTCInventoryMagic::~CTCInventoryMagic() -- destroy the main handle array and both inventory-screen bases.
// Leaf: ??1CTCInventoryMagic@@UAE@XZ
// F37-1 (agent DEF38, 2026-12-07): the base header's overload pair AddItemToInventory is declared index-first (both PASS22 branches),
//   so this destructor's vftable 0x012668EC carries the CThing& overload in slot 80 (0x005BF654, ret 14h) and the index one in slot 81
//   (0x005BF32D, ret 18h), as retail; they were swapped. The leaf is unchanged.
// Retail: 0x0072DBE0, 91 bytes, thiscall.
// Flags: none
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ONINITIALACTIVATE
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_PASS22_DTOR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CBASE_PASS22_DTOR
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22
#define FABLE_RETAIL_CTCINVENTORYMAGIC_PASS22_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/CTCInventoryMagic.h"
CTCInventoryMagic::~CTCInventoryMagic() {}