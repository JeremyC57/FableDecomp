#pragma optimize("s",on)
// CTCVillage::GetBestSecuritySweepTaskForThing(const CThing& thing) -- the best SecuritySweep task for the thing, from SecuritySweepTasks
// Leaf: ?GetBestSecuritySweepTaskForThing@CTCVillage@@QAEPAVCVillageTaskSecuritySweep@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006590F4, 16 bytes: `lea eax,[ecx+0x5C] ; push eax ; push [esp+8] ; call 0x006600BE ; ret 4`.
// Identity (PLAN6 kit P2_VIL_3; was the tiny-body stand-in CClass_006590f4::ApplyToMember_006590f4): Ego_r.pdb / FableWin.pdb
//   ?GetBestSecuritySweepTaskForThing@CTCVillage@@QAEPAVCVillageTaskSecuritySweep@@ABVCThing@@@Z (Ego_r tc_village.obj, no other retail home); the body is the one call of the landed
//   CTCVillage::GetBestTaskForThing<CVillageTaskSecuritySweep> 0x006600BE (Ego_r.pdb name set) on this+0x5C, the retail 4-byte
//   SecuritySweepTasks list (Ego_r.pdb order TorchTasks, HornTasks, PatrolTasks, CropTasks, SecuritySweepTasks, CrateTasks from +0x4C); the
//   symbol map places it by position (ref). engine/CTCVillage.h, FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCVillage.h"

CVillageTaskSecuritySweep* CTCVillage::GetBestSecuritySweepTaskForThing(const CThing& thing)
{
    return GetBestTaskForThing(thing, SecuritySweepTasks);
}
