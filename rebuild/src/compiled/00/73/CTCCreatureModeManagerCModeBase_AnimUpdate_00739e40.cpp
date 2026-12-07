// CTCCreatureModeManager::CModeBase::AnimUpdate(CAnimateThing&) -- vftable slot 2: the base mode does nothing (`ret 4`).
// Leaf: ?AnimUpdate@CModeBase@CTCCreatureModeManager@@UAEXAAVCAnimateThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739E40, 3 bytes, thiscall; vftable 0x012673CC (RTTI .?AVCModeBase@CTCCreatureModeManager@@) slot 2.
//   FableWin 0x01DD6620 ?AnimUpdate@CModeBase@CTCCreatureModeManager@@UAEXAAVCAnimateThing@@@Z (one PDB name set: Ego_r has no AnimUpdate
//   symbol for CModeBase); CModeStandBase overrides the slot with the same signature (Ego_r + FableWin ?AnimUpdate@CModeStandBase@@UAEXAAVCAnimateThing@@@Z).
// Port + respell (agent BEH43, run uAU; landing beh42 ruling 5): was ?AnimUpdate@CModeBase@@QAEXH@Z (global-namespace non-virtual stand-in
//   with an int argument on a row-local struct); now the PDB member on engine/CTCCreatureModeManager.h (`FABLE_RETAIL_CMODEBASE_VIRTUALS`
//   declares the slot; the landed IsIdleMode 0x00739E80 form).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
void CTCCreatureModeManager::CModeBase::AnimUpdate(CAnimateThing& animation)
{
}
