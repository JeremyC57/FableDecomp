// CThing::PeekGraphicBank() const -- the main game component's engine graphics bank, through the current thing manager.
// Leaf: ?PeekGraphicBank@CThing@@QBEPBVCGraphicDataBank@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7D90, 15 bytes: `mov eax,[0x13b8a1c] ; mov ecx,[eax+1Ch] ; mov eax,[ecx+161C8h] ; ret`
//   (PCurrentThingManager->Component.PMainGraphicBank's object word; `this` unused). CThingManager::PeekComponent and
//   CMainGameComponent::PeekEngineGraphics are the shared headers' inline accessors (inline in retail).
// Name evidence: Ego_r.pdb + FableWin.pdb ?PeekGraphicBank@CThing@@QBEPBVCGraphicDataBank@@XZ; engine/CThing.h declares it
//   (FABLE_RETAIL_CTHING_PASS22_GRAPHICBANK) and the landed caller 0x0077C4D0 binds it. Was the stand-in `CAnimateThing_GetMeshBank`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_PASS22_GRAPHICBANK
#define FABLE_RETAIL_CTHINGMANAGER_THINGTYPEFLAGS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_ENGINEGRAPHICS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CMainGameComponent.h"
const CGraphicDataBank* CThing::PeekGraphicBank() const
{
    return &PCurrentThingManager->PeekComponent().PeekEngineGraphics();
}
