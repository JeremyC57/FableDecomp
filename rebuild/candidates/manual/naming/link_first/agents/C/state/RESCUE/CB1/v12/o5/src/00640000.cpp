// NDisplayView::CViewBase::GetWorld() -- the world of the main game component
// Leaf: ?GetWorld@CViewBase@NDisplayView@@IAEAAVCWorld@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00640000, 9 bytes: `mov eax,[0x13b86a0] ; mov eax,[eax+24h] ; ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
#include "engine/CMainGameComponent.h"
#include "engine/NDisplayView_CViewBase.h"

CWorld& NDisplayView::CViewBase::GetWorld()
{
    return CMainGameComponent::Get()->GetWorld();
}
