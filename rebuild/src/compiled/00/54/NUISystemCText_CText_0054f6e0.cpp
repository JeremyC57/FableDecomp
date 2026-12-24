// NUISystem::CText::~CText() -- text component dtor: clear both primitive handles and the font bank, release the def's font by name through the system font manager, then the member dtors (two CEnginePrimitiveHandles, the font counted pointer, the value string) and ~CChangingStateComponent
// Leaf: ??1CText@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054F6E0, length 510 bytes; Ego_r.pdb `??1CText@NUISystem@@UAE@XZ` (the three vtable
//   stores 0x01249CCC / 0x01249CA4 / 0x01249C9C are CText's CUIInterface / CObserver (+4) / CActionParam (+0x18) tables; rtti_bases:
//   CText : CChangingStateComponent : CComponent : CUIInterface@0, CObserver@4, CActionParam@24).
// Callees: CComponent::LoadAndReturnDef() const 0x00530EC0 (Ego_r.pdb `?LoadAndReturnDef@CComponent@NUISystem@@UBE?AV?$CDefPointer@$$CBVCUIDef@NUISystem@@@@XZ`,
//   vtable slot 108; called directly because it is a virtual call on `this` inside a destructor), CDefStringTable::GetString(long) const
//   0x009D49B0 on GDefStringTable 0x013CA828, GFGetSystemManager 0x009A4EC0 (`?GFGetSystemManager@@YIPAVCSystemManager@@XZ`),
//   CFontManager::ReleaseFont(const CCharString&) 0x009E2B40, ~CCharString 0x0099EAE0, ~CBaseClass 0x0099A2E0 (each handle's base),
//   ~CWideString 0x0099B510, ~CChangingStateComponent 0x0052CCF0, operator delete 0x00BFE9BC.
// Layout: retail CText = Ego_r.pdb minus 0x30 (landed ctor 0x0054F5C0 / GetDataFromDef 0x0054ED90): Value +0x15C, PFont +0x160/+0x164,
//   Handle +0x168, HandleDropShadowBottomRight +0x170. CSystemManager::PFontManager (CCountedPointer<CFontManager>) at retail +0x84.
// Shape: CEnginePrimitiveHandle comes from its shared header (Ego_r.pdb Clear(): IsUnique test, NotifyReleased(*this), `Data = 0`; the inline
//   destructor = Clear() + the CIVCountedPointer destructor + ~CBaseClass), which stores the handle vtable before loading Data as retail does.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData<CFontBank> is 0x00419028
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER   // PFontManager at retail +0x84, as ~CText 0x0054F6E0 reads it
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#define FABLE_RETAIL_CTEXT_OVERRIDES
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CText.h"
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
CText::~CText()
{
    Handle.Clear();
    HandleDropShadowBottomRight.Clear();
    PFont.Reset(0);
    GFGetSystemManager()->GetFontManager()->ReleaseFont(LoadAndReturnDef()->Font.GetString());
}
}