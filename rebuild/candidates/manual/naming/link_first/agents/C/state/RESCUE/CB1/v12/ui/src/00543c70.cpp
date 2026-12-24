// NUISystem::CIconText::`scalar deleting destructor'(unsigned int flags) -- run ~CIconText, free the control when bit 0 is set
// Leaf: ??_GCIconText@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00543C70, 30 bytes, thiscall, `ret 4`. Compiler-generated.
// Identity (two sources): slot 0 of CIconText's primary vtable 0x012470CC (RTTI .?AVCIconText@NUISystem@@); it calls ~CIconText
//   0x005424B0 and operator delete 0x00BFE9BC; the adjustor thunks 0x00543B30 (+4) and 0x00543B40 (+0x18) jump to it. VC7.1 emits the
//   function as ??_G and the vtable / thunk entry ??_ECIconText@NUISystem@@UAEPAXI@Z as a weak alias of it (objdump -t: scl 105, no
//   array new in the TU); FableWin.pdb names the slot-0 entry ??_ECIconText@NUISystem@@UAEPAXI@Z.
// Was: the free stand-in CIconText_scalar_deleting_destructor (struct CIconText model, rebuild/src/compiled/00/54/
//   NUISystemCIconText_scalardeletingdestructor_00543c70.cpp).
// TU: the thunks, the vtables and the ??_G are emitted where the vtable is first needed, here by the helper at the end of the file. Only the ??_G is this row.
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
