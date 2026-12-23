// NUISystem::CFrontEndScreen::CFrontEndScreen(long id) -- base CChangingStateComponent(id), empty left-click action, no accept button
// Leaf: ??0CFrontEndScreen@NUISystem@@QAE@J@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x0054E3D0, 59 bytes, `ret 4`; one caller (0x0041D512); Ego_r.pdb ??0CFrontEndScreen@NUISystem@@QAE@J@Z.
// Body: CChangingStateComponent::CChangingStateComponent(id) (0x0052CC50); the three vtables of
// .?AVCFrontEndScreen@NUISystem@@ (0x012497E4 at +0, 0x012497BC at +4 CObserver, 0x012497B4 at +0x18 CActionParam);
// PLeftClickAction (CCountedPointer: Data +0x160, Info +0x164) = 0, PAcceptButton (+0x168) = 0; m_fLastInputTime is
// left uninitialised.
// Layout: retail offsets are the Ego_r.pdb ones less 0x30 (PDB m_fLastInputTime +0x18c / PLeftClickAction +0x190 /
// PAcceptButton +0x198); CFrontEndScreen::Initialise (0x0054E4B0) writes m_fLastInputTime at +0x15c and PAcceptButton at
// +0x168, so the class is modelled locally (engine/CFrontEndScreen.h has the PDB offsets).
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; class CComponent; enum EEvent; }
namespace NUISystem {
class CAction;
#include "engine/CCountedPointer.h"
class CFrontEndScreen : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CFrontEndScreen();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void Initialise();
    virtual void AddActionOnLeftClicked(CCountedPointer<NUISystem::CAction> &);
    virtual NUISystem::CComponent *GetPAcceptButton() const;

public:
    CFrontEndScreen(long id);
    float                     m_fLastInputTime;          // +0x15c
    CCountedPointer<CAction>  PLeftClickAction;          // +0x160
    CComponent*               PAcceptButton;             // +0x168
};
CFrontEndScreen::CFrontEndScreen(long id)
    : CChangingStateComponent(id), PAcceptButton(0)
{
}
}