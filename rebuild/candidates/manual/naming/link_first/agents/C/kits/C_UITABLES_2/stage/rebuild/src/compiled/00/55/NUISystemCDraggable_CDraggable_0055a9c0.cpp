// NUISystem::CDraggable::CDraggable(long) -- base CClickable(owner), the three vtables, drag position/flags/action lists reset (SnapBackIfDroppedNowhere = true), then GetDataFromDef()
// Leaf: ??0CDraggable@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055A9C0, length 91 bytes.
// Callees: CClickable::CClickable(long) @ 0x0055B460, CDraggable::GetDataFromDef @ 0x0055A890.
// Vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68 = NUISystem::CDraggable (rtti-vtables.tsv). The
// PositionBeforeDrag C2DVector's zero floats come from the shared zero register (plain dword stores);
// SnapBackIfDroppedNowhere is the only member set to true.
// Three vtables are stored by every constructor in the chain: the primary
// component interface at +0 (135 slots), the CObserver base at +4 (6 slots, then its 12-byte event
// set and the PreventObservation flag -> 0x14 bytes) and a third 4-byte interface base at +0x18.
#define FABLE_RETAIL_CSCROLLBAR_OVERRIDES
#include "engine/NUISystem_CScrollBar.h"
namespace NUISystem {
CDraggable::CDraggable(long def)
    : CClickable(def)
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
