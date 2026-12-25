// NUISystem::CIconText::~CIconText() -- clear the text and drop-shadow primitive handles and every icon handle, drop the font, release the def's font from the font manager, then the members and the changing-state component base
// Leaf: ??1CIconText@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005424B0, 627 bytes, `ret`. FableWin.pdb ??1CIconText@NUISystem@@UAE@XZ; vtables
//   0x012470CC / 0x012470A8 / 0x012470A0 (RTTI NUISystem::CIconText at +0 / +4 / +0x18: CUIInterface, CObserver, CActionParam).
// Callees: CEnginePersistentPrimitiveBase::NotifyReleased (virtual slot 3) and CIVCountedPointeeBase::Delete (slot 1) through
//   the inline CEnginePrimitiveHandle::Clear (0x0041BE70 out of line); std::for_each<CEnginePrimitiveHandle*,
//   mem_fun_ref_t<void, CEnginePrimitiveHandle> > 0x0043F360 (__fastcall, /Gr); operator delete 0x00BFE9BC (font pointer info);
//   CComponent::LoadAndReturnDef 0x00530EC0 (virtual, called directly in the destructor); CDefStringTable::GetString
//   0x009D49B0 on GDefStringTable 0x013CA828 (inline CDefString -> CCharString conversion, built in the return slot, so the
//   ReleaseFont argument is `lea`d after the GFGetSystemManager call); __fastcall GFGetSystemManager 0x009A4EC0;
//   CFontManager::ReleaseFont 0x009E2B40; ~CCharString 0x0099EAE0; free 0x00BFEA14 (vector storage); CBaseClass::~CBaseClass
//   0x0099A2E0; ~CWideString 0x0099B510; CChangingStateComponent::~CChangingStateComponent 0x0052CCF0.
// Layout (retail, as the landed ctor 0x00542330; FableWin.pdb names): Text +0x15c, DisplayText +0x160, PFont +0x164,
//   Unavailable +0x16c, TextHandle +0x170, DropShadowHandle +0x178, IconHandles +0x180, Icons +0x18c; CUIDef::Font +0x50;
//   CSystemManager::PFontManager +0x84. Vtable orders from retail RTTI: CIVCountedPointeeBase {dtor, Delete},
//   CEnginePersistentPrimitiveBase 0x012A3D60 {dtor, Delete, CollectStats (pure), NotifyReleased, WasRendered}.
// Shape: CCountedPointer<CFontBank>::Reset(0) = ReleaseData (Data = 0, Info = 0) then Data = 0 (retail's Info-then-Data
//   stores); the CIVCountedPointer release dec-tests the pointee's IVRefCount through a local copy (`dec [ecx+4]`), while the
//   CDefPointer release calls the pointee's Release() (long from the unsigned count: the `mov edx,edi` copy) on a copy taken
//   inside the null test.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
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
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_CICONTEXT_OVERRIDES
#include "stlport/fable_algorithm.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CIconText.h"
#include "engine/CSystemManager.h"
#include "engine/CFontBank.h"
// Scaffolding: the shared text of CCountedPointer<T>::Reset, specialized only to give its copy in this object the size shape it has in Fable.exe
// (0x0041947A), while ReleaseData (0x004057A0) keeps the speed shape. The state at the end of a file holds for all template members alike, so no shared form gives both.
#pragma optimize("s", on)
template <> inline void CCountedPointer<CFontBank>::Reset(CFontBank* data)
{
    ReleaseData();
    Data = data;
    if (data)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
}
#pragma optimize("", on)
class CFontManager {                     // no shared header: only the PDB method this destructor calls
public:
    void ReleaseFont(const CCharString& name);                       // 0x009E2B40
};
namespace NUISystem {
CIconText::~CIconText()
{
    TextHandle.Clear();
    DropShadowHandle.Clear();
    std::for_each(IconHandles.begin(), IconHandles.end(), std::mem_fun_ref(&CEnginePrimitiveHandle::Clear));
    PFont.Reset(0);
    GFGetSystemManager()->GetFontManager()->ReleaseFont(LoadAndReturnDef()->Font.GetString());
}
}
