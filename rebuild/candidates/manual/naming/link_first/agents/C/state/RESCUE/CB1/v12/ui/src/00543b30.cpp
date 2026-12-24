// NUISystem::CIconText::`vector deleting destructor'(unsigned int) `adjustor{4}' -- CObserver-subobject (+4) vtable entry: this -= 4, jump to the deleting destructor 0x00543C70
// Leaf: ??_ECIconText@NUISystem@@W3AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543B30, 8 bytes: `sub ecx,4 ; jmp 0x00543C70`. Compiler-generated adjustor thunk.
// Identity (two sources): slot 0 of CIconText's CObserver vtable 0x012470A8 at +4 (rtti-vtables.tsv, RTTI .?AVCIconText@NUISystem@@;
//   the catalog's "vfunc_0"), and its jump target 0x00543C70 is slot 0 of the primary vtable 0x012470CC, the class's ??_G (it calls
//   ~CIconText 0x005424B0; FableWin.pdb ??_ECIconText@NUISystem@@UAEPAXI@Z). VC7.1 names the slot-0 entry ??_E (a weak alias of ??_G
//   when the TU has no array new) and spells the thunk with the adjustor (W3 = 4); objdump -t of this object shows the leaf.
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the thunk is this row.
// Callees: ??_GCIconText@NUISystem@@UAEPAXI@Z 0x00543C70 (bound as its ??_E alias).
// Twin: 0x00543B40 is the +0x18 (CActionParam) adjustor thunk of the same vtable set.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CICONTEXT_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CIconText.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x00542330) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CIconText::CIconText(long def)
    : CChangingStateComponent(def)
{
    NoRenderNextFrame = 0;
    GetDataFromDef();
    Unavailable = false;
}

namespace {
CIconText* MakeOne(long def)
{
    return new CIconText(def);
}
}
}
