// CVillageTaskTorch::CVillageTaskTorch(CThing& thing) -- a village task for the thing: remember it (Torch) with no creature assigned yet
// Leaf: ??0CVillageTaskTorch@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065ED08, 50 bytes, thiscall, `ret 4`. Vtable 0x0125A8AC.
// Identity (proven): it stores vtable 0x0125A8AC whose RTTI is .?AVCVillageTaskTorch@@; Ego_r.pdb ??0CVillageTaskTorch@@QAE@AAVCThing@@@Z and members
//   Torch (CIntelligentPointer<CThing>, +0x08) / CreatureAssignedToTask (CIntelligentPointer<const CThing>, +0x10); its caller is CTCVillage::UpdateTorchTasks 0x00659625.
//   The manifest's "CVillageTaskHorn::CVillageTaskHorn" is propagated across byte-identical bodies.
// Callees: CBaseObject::CBaseObject() 0x0099A380, CIntelligentPointer<CThing>(CThing*) 0x004A96F0, CBaseIntelligentPointer::
//   CBaseIntelligentPointer() 0x00A01B10 (then the CIntelligentPointer<const CThing> vtable 0x01237F1C, inline).
// Shape (family M181, representative 0x0065ED08): base, vptr, then the members in declaration order. Size TU (`push [esp+0Ch]`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKTORCH
#define FABLE_RETAIL_CVILLAGETASKTORCH_VIRTUAL_ISANY
#define FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33   // CVillageTaskBase: the constructor and the destructor in the class
#include "engine/CThing.h"
#include "engine/CVillageTaskTorch.h"

CVillageTaskTorch::CVillageTaskTorch(CThing& thing)
    : Torch(&thing)
{
}
#pragma optimize("", on)   // the deleting destructor of CIntelligentPointer<const CThing> is speed code (0x0048A4F0)
