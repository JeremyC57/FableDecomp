// NUISystem::CText::`vector deleting destructor'(unsigned int) adjustor thunk -- this-0x18 (the CActionParam subobject at +0x18; `sub ecx,18h ; jmp ??_G`)
// Leaf: ??_ECText@NUISystem@@WBI@AEPAXI@Z
// Flags: none
//
// Retail 0x00550020, 8 bytes: the VC7.1 adjustor thunk in slot 0 of CText's CActionParam vtable 0x01249C9C (+0x18); it moves
// `this` back to the full object and jumps to the deleting destructor ??_G 0x00550030 (Ego_r.pdb names the slot
// ??_ECText@NUISystem@@UAEPAXI@Z). VC7.1 emits the thunk in the TU that defines the virtual destructor (precedent:
// CScrollingViewport 0x0053FC10 / 0x0053FC20), so this source is the destructor's TU: ~CText (0x0054F6E0, landed: clear both
// primitive handles and the font, then release the def's font by name through the system font manager) defined here makes
// the compiler emit ??_G and both thunks.
// Callees: ??_GCText@NUISystem@@UAEPAXI@Z 0x00550030.
// Headers: engine/CText.h (retail branch + FABLE_RETAIL_CTEXT_LAYOUT, chunk 749), engine/CSystemManager.h (GetFontManager).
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
// (0x0054F5C0) is expanded there and gives no copy of its own; the destructor stays a call.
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
