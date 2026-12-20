// NDisplayView::CViewBase::PeekWorld() -- the protected view accessor: returns the main game component's PeekWorld (CMainGameComponent::PMainGameComponent 0x013B86A0).
// Leaf: ?PeekWorld@CViewBase@NDisplayView@@IBEABVCWorld@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00640010, 9 bytes: `mov eax,[0x13b86a0] ; mov eax,[eax+24h] ; ret` (`this` unused).
// Name evidence: Ego_r.pdb 0x006793b0 + FableWin.pdb 0x0220F000 (debug\view_manager.obj) ?PeekWorld@CViewBase@NDisplayView@@IBEABVCWorld@@XZ; the four
//   protected CViewBase accessors sit in the same order (GetWorld, PeekWorld, PeekDisplayEngine, GetDisplayEngine) in both PDBs and in retail
//   0x00640000..0x00640030. Was the stand-in `GetDisplayEngine` (a made-up CViewBase view).
// Class: no shared NDisplayView::CViewBase header yet; local view with the PDB access (protected) and signatures. The body is the
//   shared CMainGameComponent inline accessor (FableWin ?PeekWorld@CMainGameComponent, inline in retail).
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
#include "engine/CMainGameComponent.h"

namespace NDisplayView {
class CViewBase {
protected:
    CWorld& GetWorld();
    const CWorld& PeekWorld() const;
    const CDisplayEngine& PeekDisplayEngine() const;
    CDisplayEngine& GetDisplayEngine();
};
}

const CWorld& NDisplayView::CViewBase::PeekWorld() const
{
    return CMainGameComponent::Get()->PeekWorld();
}
