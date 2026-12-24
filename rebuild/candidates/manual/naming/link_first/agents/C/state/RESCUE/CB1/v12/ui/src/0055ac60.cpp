// NUISystem::CDraggable::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x0055AC70
// Leaf: ??_ECDraggable@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055AC60, 8 bytes: `sub ecx,18h ; jmp 0x0055AC70`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CDraggable's CActionParam vtable 0x0124BA68 at +0x18 (rtti-vtables.tsv, RTTI .?AVCDraggable@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x0055AC70 is slot 0 of the primary vtable 0x0124BA94, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the thunk is this row.
// Callees: ??_GCDraggable@NUISystem@@UAEPAXI@Z 0x0055AC70 (bound as its ??_E alias).
// Header: engine/NUISystem_CScrollBar.h.
// Twin: 0x0055AC50 is the other adjustor thunk of the same vtable set (same TU).
#define FABLE_RETAIL_CSCROLLBAR_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CScrollBar.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x0055A9C0) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CDraggable::CDraggable(long def)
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

namespace {
CDraggable* MakeOne(long def)
{
    return new CDraggable(def);
}
}
}
