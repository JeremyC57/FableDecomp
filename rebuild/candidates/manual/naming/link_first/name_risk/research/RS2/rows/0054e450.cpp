// NUISystem::CFrontEndScreen::~CFrontEndScreen() -- release the left-click action, then the CChangingStateComponent base
// Leaf: ??1CFrontEndScreen@NUISystem@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe @ 0x0054E450, 95 bytes, tail `jmp` to ~CChangingStateComponent 0x0052CCF0. Stores the three
// CFrontEndScreen vptrs (0x012497E4 at +0, 0x012497BC at +4, 0x012497B4 at +0x18; COL .?AVCFrontEndScreen@NUISystem@@ :
// CChangingStateComponent : CComponent : CUIInterface, CObserver at +4, CActionParam at +0x18, per slots.py), then the
// PLeftClickAction counted-pointer destructor (+0x160: --count on the info block, re-read; at zero its destroy thunk on
// the item and operator delete 0x00BFE9BC on the block; Data = Info = 0).
// Layout: retail CFrontEndScreen PLeftClickAction +0x160 (Ego_r.pdb +0x190; engine/CFrontEndScreen.h carries the PDB
// offsets, retail's 12-byte STLport containers put it 0x30 lower). CCountedPointer model as the ??_G 0x0041BDF0 row.
// Shape: /O2 (16-aligned entry); empty destructor body.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CChangingStateComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; class CComponent; enum EEvent; }
namespace NUISystem {
class CAction;
class CFrontEndScreen : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CFrontEndScreen();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void Initialise();
    virtual void AddActionOnLeftClicked(CCountedPointer<NUISystem::CAction> &);
    virtual NUISystem::CComponent *GetPAcceptButton() const;

public:
    unsigned char _tail_of_base[4];                      // the shared base class is 4 bytes shorter than retail's
    CCountedPointer<CAction> PLeftClickAction;           // +0x160
};
CFrontEndScreen::~CFrontEndScreen()
{
}
}