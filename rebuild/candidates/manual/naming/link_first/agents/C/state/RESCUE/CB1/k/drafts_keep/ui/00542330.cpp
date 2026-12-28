// CIconText::CIconText(long) -- initialize UI text, font pointer, primitive handles and icon vectors
// Leaf: ??0CIconText@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00542330, 178 bytes, `ret 4`.
// Bases (type information of Fable.exe): CChangingStateComponent, CComponent and CUIInterface at +0x00, CObserver at +0x04, CActionParam at +0x18;
//   vtables 0x012470CC / 0x012470A8 / 0x012470A0.
// Callees: CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50 (the manifest's CDraggableInto is propagated), CWideString::CWideString()
//   0x0099AED0, CBaseClass::CBaseClass() 0x0099A2D0 (both handles), CIconText::GetDataFromDef() 0x00541FD0.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR_DECL_ONLY   // only declared: the destructor 0x0041C4A0 is a strong function of its own row
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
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
#include "engine/NUISystem_CIconText.h"
namespace NUISystem {
CIconText::CIconText(long def)
    : CChangingStateComponent(def)
{
    NoRenderNextFrame = 0;
    GetDataFromDef();
    Unavailable = false;
}
}
