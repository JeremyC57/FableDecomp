// CTCInventoryWeapons::OnItemSelected(long, bool*) -- slot 33: clears the caller's flag, and when the def index is an augmentation, makes it the active weapon (no menu entry)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CBCEA, 40 bytes. rtti-vtables: CTCInventoryWeapons 0x01253FF4 slot 33
// (the same slot is labelled CTCInventory::OnItemSelected at 0x00583E26; the real name is unknown, catalog label kept).
// Callees: the free `__fastcall` IsWeapon(long) @ 0x005D97F0 (argument in ecx),
//          CTCInventoryWeapons::SetThingAsActiveWeapon(long, NUISystem::CComponent*) @ 0x005CB2B0.
//
// Shape: the out-flag pointer is loaded before `push esi` and the def index into ecx after it, then the byte store
// `mov byte ptr [eax],0` precedes the call (`*handled = false;` first); the def index is re-pushed from its slot for
// SetThingAsActiveWeapon (`push 0 ; push dword ptr [esp+0Ch]`). Size TU (`#pragma optimize("s", on)`). No member is
// touched, so the model is the bare class.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005cbcea (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnItemSelected@CTCInventoryWeapons@@UAEXJAA_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_HIGHLIGHTEDITEM
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_INVENTORY_SELECT_PASS33
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCInventoryItem.h"

#pragma optimize("s", on)
void CTCInventoryWeapons::OnItemSelected(long itemDefIndex, bool& handled)
{
    handled = false;
    if (CTCInventoryItem::IsWeapon(itemDefIndex))
        SetThingAsActiveWeapon(itemDefIndex, 0);
}
