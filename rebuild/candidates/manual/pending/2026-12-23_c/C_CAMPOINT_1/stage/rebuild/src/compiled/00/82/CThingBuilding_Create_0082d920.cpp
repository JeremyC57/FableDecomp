// CThingBuilding::Create(def_index, position, creation_type, script_name) -- allocates and builds a building, gives it its physics and activates it; null when a step
//   fails
// Leaf: ?Create@CThingBuilding@@SIPAV1@JABVC3DVector@@JABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082D920, 153 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CThingBuilding::Alloc 0x0052AC10, CThingGameObject::ConstructFromParams 0x008388D0, CTCParamsPhysicsBase::CTCParamsPhysicsBase 0x006A06E0,
//   CThing::DoActivationSequence 0x004C9CA0.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCParamsPhysicsBase.h"

bool CThingBuilding::ConstructFromParams(long def_index, const C3DVector& position, long creation_type, const CCharString& script_name)      // 0x0082CFD0
{
    return CThingGameObject::ConstructFromParams(def_index, position, creation_type, 1, script_name, 0, 0, true);
}

CThingBuilding* FABLE_FASTCALL CThingBuilding::Create(long def_index, const C3DVector& position, long creation_type, const CCharString& script_name)
{
    CThingBuilding* building = (CThingBuilding*)Alloc();
    CThingBuilding* result = 0;
    if (building && building->ConstructFromParams(def_index, position, creation_type, script_name)) {
        building->GetPhysicsTC()->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
        if (building->DoActivationSequence())
            result = building;
    }
    return result;
}
