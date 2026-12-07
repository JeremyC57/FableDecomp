// NInventory::CTCInventoryBase::OnItemDeselected(long, bool&) -- the base's empty slot-35 handler
// Leaf: ?OnItemDeselected@CTCInventoryBase@NInventory@@UAEXJAA_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A230, 3 bytes: `ret 8`. Slot 35 of NInventory::CTCInventoryBase's vtable 0x01253DBC
//   and of every derived inventory table (0x01256AD4 CTCInventoryAbilities among them).
// Port (agent DEF38, 2026-12-07, R37-1): onto engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_VTABLE declares the
//   slot); was a row-local struct with the non-virtual stand-in OnItemDeselected(int, int) (?OnItemDeselected@CTCInventoryBase@@QAEXHH@Z).
//   Name: Ego_r.pdb + FableWin.pdb ?OnItemDeselected@CTCInventoryBase@NInventory@@UAEXJAA_N@Z.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::OnItemDeselected(long itemDefIndex, bool& handled)
{
}
