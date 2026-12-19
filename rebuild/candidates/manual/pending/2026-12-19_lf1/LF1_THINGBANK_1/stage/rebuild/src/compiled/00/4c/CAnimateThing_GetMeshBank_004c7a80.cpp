// CThing::GetSampleBank() const -- the main game component's sample bank, through the current thing manager.
// Leaf: ?GetSampleBank@CThing@@QBEAAVCASoundBank@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7A80, 12 bytes: `mov eax,[0x13b8a1c] ; mov ecx,[eax+1Ch] ; mov eax,[ecx+10h] ; ret`
//   (PCurrentThingManager->Component.PSampleBank; `this` unused). CThingManager::PeekComponent and CMainGameComponent::GetSampleBank are
//   the shared headers' inline accessors (FableWin.pdb / Ego_r.pdb, inline in retail).
// Name evidence: Ego_r.pdb + FableWin.pdb ?GetSampleBank@CThing@@QBEAAVCASoundBank@@XZ; engine/CThing.h declares it (FABLE_RETAIL_CTHING_MOREACCESS)
//   and 8 landed callers bind it. Was the stand-in `CAnimateThing_GetMeshBank` (a made-up global view).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGMANAGER_THINGTYPEFLAGS
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CMainGameComponent.h"
CASoundBank& CThing::GetSampleBank() const
{
    return PCurrentThingManager->PeekComponent().GetSampleBank();
}
