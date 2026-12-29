// NInventory::CTCInventoryBase::ProcessTradeAction() -- the base's empty slot-68 handler (CTCInventoryTrade overrides it, 0x005AEBFE)
// Leaf: ?ProcessTradeAction@CTCInventoryBase@NInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E7D43, 1 byte: `ret`. Slot 68 of NInventory::CTCInventoryBase's vtable 0x01253DBC and
//   of the derived inventory tables (0x01256AD4 CTCInventoryAbilities among them).
// Port (agent DEF38, 2026-12-07, R37-1): onto engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_VTABLE declares the
//   slot); was a row-local struct with the non-virtual stand-in ?ProcessTradeAction@CTCInventoryBase@@QAEXXZ.
//   Name: FableWin.pdb (one PDB) ?ProcessTradeAction@CTCInventoryBase@NInventory@@UAEXXZ.
// Size mode: 0x004E7D43 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::ProcessTradeAction()
{
}
