// NUISystem::CScrollableList::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x005562F0
// Leaf: ??_ECScrollableList@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x005562E0, 8 bytes: `sub ecx,18h ; jmp 0x005562F0`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CScrollableList's CActionParam vtable 0x0124A700 at +0x18 (rtti-vtables.tsv, RTTI .?AVCScrollableList@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x005562F0 is slot 0 of the primary vtable 0x0124A72C, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the thunk is this row.
// Callees: ??_GCScrollableList@NUISystem@@UAEPAXI@Z 0x005562F0 (bound as its ??_E alias).
// Header: engine/NUISystem_CScrollableList.h.
// Twin: 0x005562D0 is the other adjustor thunk of the same vtable set (same TU).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CScrollableList.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x00555180) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CScrollableList::CScrollableList(long def)
    : CChangingStateComponent(def)
    , ScrollTimer(0.0f)
    , PUpArrow(0)
    , PDownArrow(0)
    , UpArrowActive(false)
    , DownArrowActive(false)
{
}

namespace {
CScrollableList* MakeOne(long def)
{
    return new CScrollableList(def);
}
}
}
