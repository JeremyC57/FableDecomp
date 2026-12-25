// NUISystem::CDraggable::CDraggable(const CDraggable& other) -- copy constructor: copy the clickable base, start a fresh draggable (zero pre-drag position, not dragged, no drop action lists, snap back if dropped nowhere, no layer change) and reload its data from the def
// Leaf: ??0CDraggable@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe @ 0x0055AA20, 91 bytes, thiscall `ret 4`.
// Identity (proven): stores CDraggable's three vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68 (RTTI NUISystem::CDraggable,
// direct base CClickable) after CClickable's copy constructor 0x0055B4C0; Ego_r.pdb holds exactly two CDraggable
// constructors, (long) = 0x0055A9C0 (landed, over CClickable(long) 0x0055B460) and this one.
// Callees: CClickable(const CClickable&) 0x0055B4C0, CDraggable::GetDataFromDef() 0x0055A890 (Ego_r.pdb
// ?GetDataFromDef@CDraggable@NUISystem@@QAEXXZ: called only by the two constructors, reads the def through virtual slot
// 0x1B0; reloc_bindings' RegisterDragging@CDraggable_Retail and the manifest's "SetupRumbleAction_Weak" are stand-ins).
// Shape: the base copy, the three vptrs, then the members in declaration order from one zero register:
// PositionBeforeDrag = C2DVector(0, 0) (two integer zero stores), WasDragged, the two list pointers,
// SnapBackIfDroppedNowhere = true (`mov byte ptr [esi+1A8h],1`), ChangeLayer = false, then GetDataFromDef().
// Layout: CDraggable members at Ego_r.pdb offset - 0x30: PositionBeforeDrag +0x194, WasDragged +0x19C,
// PActionsOnDropped +0x1A0, PActionsOnDroppedNowhere +0x1A4, SnapBackIfDroppedNowhere +0x1A8, ChangeLayer +0x1A9 (size 0x1AC).
#define FABLE_RETAIL_CSCROLLBAR_OVERRIDES
#include "engine/NUISystem_CScrollBar.h"
namespace NUISystem {
CDraggable::CDraggable(const CDraggable& other)
    : CClickable(other)
    , PositionBeforeDrag(0.0f, 0.0f)
    , WasDragged(false)
    , PActionsOnDropped(0)
    , PActionsOnDroppedNowhere(0)
    , SnapBackIfDroppedNowhere(true)
    , ChangeLayer(false)
{
    GetDataFromDef();
}
}
