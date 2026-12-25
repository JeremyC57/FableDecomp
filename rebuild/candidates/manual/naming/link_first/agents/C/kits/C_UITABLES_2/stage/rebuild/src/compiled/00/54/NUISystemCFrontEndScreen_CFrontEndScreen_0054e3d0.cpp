// NUISystem::CFrontEndScreen::CFrontEndScreen(long id) -- base CChangingStateComponent(id), empty left-click action, no accept button
// Leaf: ??0CFrontEndScreen@NUISystem@@QAE@J@Z
// Retail: Fable.exe @ 0x0054E3D0, 59 bytes, `ret 4`; one caller (0x0041D512); Ego_r.pdb ??0CFrontEndScreen@NUISystem@@QAE@J@Z.
// Body: CChangingStateComponent::CChangingStateComponent(id) (0x0052CC50); the three vtables of
// .?AVCFrontEndScreen@NUISystem@@ (0x012497E4 at +0, 0x012497BC at +4 CObserver, 0x012497B4 at +0x18 CActionParam);
// PLeftClickAction (CCountedPointer: Data +0x160, Info +0x164) = 0, PAcceptButton (+0x168) = 0; m_fLastInputTime is
// left uninitialised.
// Layout: retail offsets are the Ego_r.pdb ones less 0x30 (PDB m_fLastInputTime +0x18c / PLeftClickAction +0x190 /
// PAcceptButton +0x198); CFrontEndScreen::Initialise (0x0054E4B0) writes m_fLastInputTime at +0x15c and PAcceptButton at +0x168.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CFRONTENDSCREEN_MEMBERS
#define FABLE_RETAIL_CFRONTENDSCREEN_OVERRIDES
#include "engine/NUISystem_CFrontEndScreen.h"
namespace NUISystem {
CFrontEndScreen::CFrontEndScreen(long def)
    : CChangingStateComponent(def)
    , PAcceptButton(0)
{
}
}
