// NUISystem::CText::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECText@NUISystem@@WBI@AEPAXI@Z
// Flags: none
//
// Retail 0x00550020, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CText's CActionParam vtable 0x01249C9C (+0x18); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x00550030 (Ego_r.pdb names the slot
// ??_ECText@NUISystem@@UAEPAXI@Z). VC7.1 emits the thunk in the TU that defines the virtual destructor (precedent:
// CScrollingViewport 0x0053FC10 / 0x0053FC20), and in any other TU that needs the class's tables, as this one does for MakeOne below.
// Callees: ??_GCText@NUISystem@@UAEPAXI@Z 0x00550030.
// Headers: engine/CText.h (retail branch + FABLE_RETAIL_CTEXT_LAYOUT, chunk 749), engine/NUISystem_CUIDef.h and engine/CDefPointer.h (the constructor's GetDataFromDef).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData<CFontBank> is 0x00419028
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
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#define FABLE_RETAIL_CTEXT_OVERRIDES
#include "fable_compiler.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CText.h"
namespace NUISystem {
// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x0054F5C0) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE CText::CText(long id)
    : CChangingStateComponent(id), NoRenderNextFrame(0)
{
    GetDataFromDef();
    Unavailable = false;
}

namespace {
CText* MakeOne(long def)
{
    return new CText(def);
}
}
}
