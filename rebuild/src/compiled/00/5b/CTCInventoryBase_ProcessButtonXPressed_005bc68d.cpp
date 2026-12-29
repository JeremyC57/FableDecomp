// NInventory::CTCInventoryBase::ProcessButtonXPressed() -- empty base handler
// Leaf: ?ProcessButtonXPressed@CTCInventoryBase@NInventory@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC68D, 1 byte (`ret`); slot 52 of NInventory::CTCInventoryBase's vtable 0x01253DBC, and
//   the same slot of three derived vftables (dwords 0x0124363C, 0x0124F1EC, 0x01250EB4, 0x01253104).
// Name: Ego_r.pdb + FableWin.pdb ?ProcessButtonXPressed@CTCInventoryBase@NInventory@@UAEXXZ. Ego_r.exe defines the CTCInventoryBase input
//   handlers as one run (A/B/X/Y Pressed, Held, Released, then the D-pad releases) with the same sizes as retail 0x005BC638..0x005BC6AB.
// Header: engine/NInventory_CTCInventoryBase.h; FABLE_RETAIL_CTCINVENTORYBASE_VTABLE declares slot 52 (the 0x005BC66F row's opt-in set).
// New manifest row (missing-code inventory, kit MC3_SMALL_1): no manifest line held it.
// Size mode: 0x005BC68D is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#include "engine/NInventory_CTCInventoryBase.h"

void NInventory::CTCInventoryBase::ProcessButtonXPressed()
{
}
