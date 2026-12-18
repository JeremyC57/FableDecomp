#pragma optimize("s",on)
// CTCVillage::GetBestPatrolTaskForThing(const CThing& thing) -- the best Patrol task for the thing, from PatrolTasks
// Leaf: ?GetBestPatrolTaskForThing@CTCVillage@@QAEPAVCVillageTaskPatrol@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00658E90, 16 bytes: `lea eax,[ecx+0x54] ; push eax ; push [esp+8] ; call 0x0065F856 ; ret 4`.
// Identity (PLAN6 kit P2_VIL_3; was the tiny-body stand-in CClass_00658e90::ApplyToMember_00658e90): Ego_r.pdb / FableWin.pdb
//   ?GetBestPatrolTaskForThing@CTCVillage@@QAEPAVCVillageTaskPatrol@@ABVCThing@@@Z (Ego_r tc_village.obj, no other retail home); the body is the one call of the landed
//   CTCVillage::GetBestTaskForThing<CVillageTaskPatrol> 0x0065F856 (Ego_r.pdb name set) on this+0x54, the retail 4-byte
//   PatrolTasks list (Ego_r.pdb order TorchTasks, HornTasks, PatrolTasks, CropTasks, SecuritySweepTasks, CrateTasks from +0x4C); the
//   symbol map places it by position (ref). the PATROLTASK opt-in declares it (row 0x0093F3C0 already binds it); engine/CTCVillage.h, FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_PATROLTASK
#define FABLE_RETAIL_CTCVILLAGE_GETBESTTASKS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCVillage.h"

CVillageTaskPatrol* CTCVillage::GetBestPatrolTaskForThing(const CThing& thing)
{
    return GetBestTaskForThing(thing, PatrolTasks);
}
