// Leaf: ?AddActionOnLeftClicked@CFrontEndScreen@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// NUISystem::CFrontEndScreen::AddActionOnLeftClicked(CCountedPointer<CAction>&) -- store the screen's left-click action (counted-pointer assignment)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members Count->RefCount, Destroy->DeleteFunc, Item->Data are the header CCPPointerInfo's (same offsets).
// Retail 0x0054E4F0, 86 bytes (primary vtable 0x012497E4 slot 71, `ret 4`). Inline CCountedPointer::operator=: the source
// Data/Info bound to locals first, the old block released (destroy thunk +4 on the item +8, operator delete 0x00BFE9BC).
// Same shape as the landed 0x00992470 (member at +0x170 there). Name: Ego_r.pdb
// ?AddActionOnLeftClicked@CFrontEndScreen@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z.
// Layout: PLeftClickAction +0x160, m_fLastInputTime +0x15C (0x30 below their PDB offsets, as in the landed rows 0x0054E4B0 / 0x0054E3D0).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; class CComponent; enum EEvent; }
namespace NUISystem {
class CFrontEndScreen : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CFrontEndScreen();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void Initialise();
    virtual void AddActionOnLeftClicked(CCountedPointer<NUISystem::CAction> &);
    virtual NUISystem::CComponent *GetPAcceptButton() const;

public:
 float m_fLastInputTime;                      // +0x15c
 CCountedPointer<CAction> PLeftClickAction;   // +0x160
};
void CFrontEndScreen::AddActionOnLeftClicked(CCountedPointer<NUISystem::CAction> & action)
{
 PLeftClickAction = action;
}
}
// The inline functions of the pointer are templates: VC7.1 compiles their unused copies with the setting at the end of the file, and
// Fable.exe has them size-optimised (ReleaseData 0x00429160, ShareData 0x0053CEAE).
#pragma optimize("s", on)
