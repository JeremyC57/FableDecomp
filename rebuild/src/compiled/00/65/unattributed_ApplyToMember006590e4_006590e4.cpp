#pragma optimize("s",on)
// CTCVillage::GetBestCropTaskForThing(const CThing& thing) -- the best PickCrops task for the thing, from CropTasks
// Leaf: ?GetBestCropTaskForThing@CTCVillage@@QAEPAVCVillageTaskPickCrops@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006590E4, 16 bytes: `lea eax,[ecx+0x58] ; push eax ; push [esp+8] ; call 0x00660090 ; ret 4`.
// Identity (PLAN6 kit P2_VIL_3; was the tiny-body stand-in CClass_006590e4::ApplyToMember_006590e4): Ego_r.pdb / FableWin.pdb
//   ?GetBestCropTaskForThing@CTCVillage@@QAEPAVCVillageTaskPickCrops@@ABVCThing@@@Z (Ego_r tc_village.obj, no other retail home); the body is the one call of the landed
//   CTCVillage::GetBestTaskForThing<CVillageTaskPickCrops> 0x00660090 (Ego_r.pdb name set) on this+0x58, the retail 4-byte
//   CropTasks list (Ego_r.pdb order TorchTasks, HornTasks, PatrolTasks, CropTasks, SecuritySweepTasks, CrateTasks from +0x4C); the
//   symbol map places it by position (ref). engine/CTCVillage.h, FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCVillage.h"

CVillageTaskPickCrops* CTCVillage::GetBestCropTaskForThing(const CThing& thing)
{
    return GetBestTaskForThing(thing, CropTasks);
}
