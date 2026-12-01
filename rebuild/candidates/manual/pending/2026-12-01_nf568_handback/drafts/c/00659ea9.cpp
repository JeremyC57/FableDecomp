// CTCVillage::RemoveThingFromAllTasks(const CThing&) -- removes the thing from each of the six village task lists (torch, horn, patrol, pick-crops, security sweep, carry crate)
// Leaf: ?RemoveThingFromAllTasks@CTCVillage@@AAEXABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00659EA9, length 83 bytes (PDB `?RemoveThingFromAllTasks@CTCVillage@@AAEXABVCThing@@@Z`).
// Callees: CTCVillage::RemoveThingFromTaskList<T>(const CThing&, list<CCountedPointer<T> >&) for T = CVillageTaskTorch
// @ 0x00660787, CVillageTaskHorn @ 0x00660894, CVillageTaskPatrol @ 0x0066090A, CVillageTaskPickCrops @ 0x00660980,
// CVillageTaskSecuritySweep @ 0x006609F6, CVillageTaskCarryCrate @ 0x00660A6C (the manifest names every one
// "<CVillageTaskTorch>", a propagated label).
// Size TU (every list address formed in eax; the speed form rotates eax/ecx/edx): `optimize("s",on)`, after the includes (F519-3).
// Shape: six calls in source order; `this` is still in ecx for the first (`mov ecx,esi` only from the second on).
// Naming (NF568, one-binder closure): the row-local CTCVillage / CTaskList model is replaced by engine/CTCVillage.h's retail branch
//   (task lists +0x4C..+0x60 as std::list<CCountedPointer<T> >, asserted; FABLE_RETAIL_HORN_TASKS declares RemoveThingFromAllTasks, private,
//   FABLE_RETAIL_CTCVILLAGE_UPDATE_TORCH_PASS27 the private const template RemoveThingFromTaskList<T>), so each call binds its target's
//   PDB self ??$RemoveThingFromTaskList@V<T>@@@CTCVillage@@ABEXABVCThing@@AAV?$list@V?$CCountedPointer@V<T>@@@@...@std@@@Z (was the
//   CTaskList stand-in QAE spelling).
#define FABLE_RETAIL_HORN_TASKS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_UPDATE_TORCH_PASS27
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CTCVillage.h"
#pragma optimize("s", on)

void CTCVillage::RemoveThingFromAllTasks(const CThing& thing)
{
    RemoveThingFromTaskList(thing, TorchTasks);
    RemoveThingFromTaskList(thing, HornTasks);
    RemoveThingFromTaskList(thing, PatrolTasks);
    RemoveThingFromTaskList(thing, CropTasks);
    RemoveThingFromTaskList(thing, SecuritySweepTasks);
    RemoveThingFromTaskList(thing, CrateTasks);
}
