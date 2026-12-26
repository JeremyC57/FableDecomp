// CVillageTaskPickCrops::CVillageTaskPickCrops(CThingObject& thing) -- a village task for the thing: remember it (Crop) with no creature assigned yet
// Leaf: ??0CVillageTaskPickCrops@@QAE@AAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065EEFF, 50 bytes, thiscall, `ret 4`. Vtable 0x0125A928.
// Identity (proven): it stores vtable 0x0125A928 whose RTTI is .?AVCVillageTaskPickCrops@@; Ego_r.pdb ??0CVillageTaskPickCrops@@QAE@AAVCThingObject@@@Z and members
//   Crop (CIntelligentPointer<CThingObject>, +0x08) / CreatureAssignedToTask (CIntelligentPointer<const CThing>, +0x10); its caller is CTCVillage::AddThingToVillage 0x0065B854.
//   The manifest's "CVillageTaskHorn::CVillageTaskHorn" is propagated across byte-identical bodies.
// Callees: CBaseObject::CBaseObject() 0x0099A380, CIntelligentPointer<CThingObject>(CThingObject*) 0x0065E133, CBaseIntelligentPointer::
//   CBaseIntelligentPointer() 0x00A01B10 (then the CIntelligentPointer<const CThing> vtable 0x01237F1C, inline).
// Shape (family M181, representative 0x0065ED08): base, vptr, then the members in declaration order. Size TU (`push [esp+0Ch]`).
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#define FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33   // CVillageTaskBase: the constructor and the destructor in the class
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingObject.h"
#include "engine/CVillageTaskPickCrops.h"

CVillageTaskPickCrops::CVillageTaskPickCrops(CThingObject& thing)
    : Crop(&thing)
{
}
#pragma optimize("", on)   // the deleting destructor of CIntelligentPointer<const CThing> is speed code (0x0048A4F0)
