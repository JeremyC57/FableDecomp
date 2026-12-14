// CTCInventoryWeapons::SetHighlightedWeaponAsActiveWeapon() -- makes the highlighted inventory item (when there is one) the active weapon, with no menu entry
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CBD12, 24 bytes.
// Callees: CTCInventoryBase::GetHighlightedItem @ 0x005BCAE3 (landed; the selected category's highlighted item def index,
//          0 when there are no categories), CTCInventoryWeapons::SetThingAsActiveWeapon(long, NUISystem::CComponent*)
//          @ 0x005CB2B0.
//
// Shape: `call ; test eax,eax ; jle ; push 0 ; push eax ; mov ecx,esi ; call` -- a signed `> 0` guard on the call
// result held in eax (a named local), the null menu entry pushed first. Size TU (`#pragma optimize("s", on)`, the
// weapons module). No member is touched. Local model.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005cbd12 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetHighlightedWeaponAsActiveWeapon@CTCInventoryWeapons@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_INVENTORY_HIGHLIGHT_PASS33
#include "engine/CTCInventoryWeapons.h"

#pragma optimize("s", on)
void CTCInventoryWeapons::SetHighlightedWeaponAsActiveWeapon()
{
    const long itemDefIndex = GetHighlightedItem();
    if (itemDefIndex > 0)
        SetThingAsActiveWeapon(itemDefIndex, 0);
}
