// CTCInventoryWeapons::OnItemSelected(long, bool*) -- slot 33: clears the caller's flag, and when the def index is a weapon, makes it the active weapon (no menu entry)
// Leaf: ?OnItemSelected@CTCInventoryWeapons@@QAEXJPA_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005CBCEA, 40 bytes. rtti-vtables: CTCInventoryWeapons 0x01253FF4 slot 33
// (the same slot is labelled CTCInventory::OnItemSelected at 0x00583E26; the real name is unknown, catalog label kept).
// Callees: CTCInventoryItem::IsWeapon(long) @ 0x005D97F0 (static `__fastcall`, argument in ecx),
//          CTCInventoryWeapons::SetThingAsActiveWeapon(long, NUISystem::CComponent*) @ 0x005CB2B0.
// WN1B (wfn1, 2026-12-01; one-binder closure): 0x005D97F0 is Ego_r.pdb / FableWin.pdb ?IsWeapon@CTCInventoryItem@@SI_NJ@Z (the
//   target's self; its body asks the def for a CWeaponDef sub-def, and engine/CTCInventoryItem.h's FABLE_RETAIL_CTCINVENTORYITEM_KINDS
//   declares it, as the landed 0x005AF64E binds it); IsAugmentation is the separate static at 0x005D9870. Was the free stand-in
//   ?IsAugmentation@@YI_NJ@Z.
//
// Shape: the out-flag pointer is loaded before `push esi` and the def index into ecx after it, then the byte store
// `mov byte ptr [eax],0` precedes the call (`*handled = false;` first); the def index is re-pushed from its slot for
// SetThingAsActiveWeapon (`push 0 ; push dword ptr [esp+0Ch]`). Size TU (`#pragma optimize("s", on)`). No member is
// touched, so the model is the bare class.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
class CWideString;
#include "engine/CTCInventoryItem.h"
#pragma optimize("s", on)
namespace NUISystem { class CComponent; }
class CTCInventoryWeapons { public:
    void SetThingAsActiveWeapon(long defIndex, NUISystem::CComponent* menuEntry);   // 0x005CB2B0
    void OnItemSelected(long defIndex, bool* handled);
};
void CTCInventoryWeapons::OnItemSelected(long defIndex, bool* handled)
{
    *handled = false;
    if (CTCInventoryItem::IsWeapon(defIndex))
        SetThingAsActiveWeapon(defIndex, 0);
}
