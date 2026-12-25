// NUISystem::CFrontEndScreen::~CFrontEndScreen() -- release the left-click action, then the CChangingStateComponent base
// Leaf: ??1CFrontEndScreen@NUISystem@@UAE@XZ
// Retail: Fable.exe @ 0x0054E450, 95 bytes, tail `jmp` to ~CChangingStateComponent 0x0052CCF0. Stores the three
// CFrontEndScreen vptrs (0x012497E4 at +0, 0x012497BC at +4, 0x012497B4 at +0x18; COL .?AVCFrontEndScreen@NUISystem@@ :
// CChangingStateComponent : CComponent : CUIInterface, CObserver at +4, CActionParam at +0x18, per slots.py), then the
// PLeftClickAction counted-pointer destructor (+0x160: --count on the info block, re-read; at zero its destroy thunk on
// the item and operator delete 0x00BFE9BC on the block; Data = Info = 0).
// Layout: retail CFrontEndScreen PLeftClickAction +0x160 (Ego_r.pdb +0x190; engine/CFrontEndScreen.h carries the PDB
// Shape: /O2 (16-aligned entry); empty destructor body.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_SIZE_BODIES
#define FABLE_RETAIL_CFRONTENDSCREEN_MEMBERS
#define FABLE_RETAIL_CFRONTENDSCREEN_OVERRIDES
#include "engine/NUISystem_CFrontEndScreen.h"
#include "engine/NUISystem_CountedPointerSizeBodies.h"
namespace NUISystem {
CFrontEndScreen::~CFrontEndScreen()
{
}
}
