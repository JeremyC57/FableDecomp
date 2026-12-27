// NDisplayView::CViewBase::GetDisplayEngine() -- the display engine of the main game component
// Leaf: ?GetDisplayEngine@CViewBase@NDisplayView@@IAEAAVCDisplayEngine@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00640030, 9 bytes: `mov eax,[0x13b86a0] ; mov eax,[eax+28h] ; ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
#include "engine/CMainGameComponent.h"
#include "engine/NDisplayView_CViewBase.h"

CDisplayEngine& NDisplayView::CViewBase::GetDisplayEngine()
{
    return CMainGameComponent::Get()->GetDisplayEngine();
}
