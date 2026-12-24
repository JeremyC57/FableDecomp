// NUISystem::CFrontEndScreen::`vector deleting destructor'(unsigned int) `adjustor{24}' -- CActionParam-subobject (+0x18) vtable entry: this -= 0x18, jump to the deleting destructor 0x0054E580
// Leaf: ??_ECFrontEndScreen@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054E570, 8 bytes: `sub ecx,18h ; jmp 0x0054E580`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CFrontEndScreen's CActionParam vtable 0x012497B4 at +0x18 (rtti-vtables.tsv, RTTI .?AVCFrontEndScreen@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x0054E580 is slot 0 of the primary vtable 0x012497E4, the class's ??_G. VC7.1 names
//   the slot-0 entry ??_E (a weak alias of ??_G when the TU has no array new) and spells the thunk with the adjustor (W3 = 4,
//   WBI@ = 24); objdump -t of this object shows the leaf.
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the thunk is this row.
// Callees: ??_GCFrontEndScreen@NUISystem@@UAEPAXI@Z 0x0054E580 (bound as its ??_E alias).
// Header: engine/NUISystem_CFrontEndScreen.h.
// Twin: 0x0054E560 is the other adjustor thunk of the same vtable set (same TU).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CFRONTENDSCREEN_MEMBERS
#define FABLE_RETAIL_CFRONTENDSCREEN_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CFrontEndScreen.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x0054E3D0) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CFrontEndScreen::CFrontEndScreen(long def)
    : CChangingStateComponent(def)
    , PAcceptButton(0)
{
}

namespace {
CFrontEndScreen* MakeOne(long def)
{
    return new CFrontEndScreen(def);
}
}
}
