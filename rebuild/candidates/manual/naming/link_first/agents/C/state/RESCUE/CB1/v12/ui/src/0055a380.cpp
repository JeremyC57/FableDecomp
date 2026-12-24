// NUISystem::CScrollBar::`vector deleting destructor'(unsigned int) adjustor thunk -- this-4 (the CObserver subobject at +4; `sub ecx,4 ; jmp ??_G`)
// Leaf: ??_ECScrollBar@NUISystem@@W3AEPAXI@Z
// Flags: none
//
// Retail 0x0055A380, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CScrollBar's CObserver vtable 0x0124B7BC (+4); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x0055A3A0 (slot 0 of the primary vtable 0x0124B7E4).
// VC7.1 names the slot-0 entry of a class with no array delete `??_E` and emits the thunks in
// each TU that needs the vtable, here by the helper at the end of the file.
// Callees: ??_GCScrollBar@NUISystem@@UAEPAXI@Z 0x0055A3A0.
// Header: engine/NUISystem_CScrollBar.h (new, chunk 726 model).
#define FABLE_RETAIL_CSCROLLBAR_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CScrollBar.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x00559830) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CScrollBar::CScrollBar(long def)
    : CDraggable(def)
    , PActionsOnDraggedUp(0)
    , PActionsOnDraggedDown(0)
    , AmountActionsUp(0)
    , AmountActionsDown(0)
    , MaxAmountActionsUp(0)
    , MaxAmountActionsDown(0)
{
    GetDataFromDef();
}

namespace {
CScrollBar* MakeOne(long def)
{
    return new CScrollBar(def);
}
}
}
