// Leaf: ?GetCameraPhysicsMeshObject@CTCCameraCollision@@QBE?AVCPhysicsMeshObject@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCAMERACOLLISIONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKPHYSICSMESHINFO
#define FABLE_RETAIL_CTCCAMERACOLLISION_ONCREATE
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_MESH_OBJECT_POSITION_CTOR_PASS31
#define FABLE_RETAIL_PHYSICS_INFO_CAMERA_MESH_PASS33
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CTCCameraCollision.h"
#include "engine/CCameraCollisionDef.h"
#include "engine/CWorld.h"
#include "engine/CMeshDataBank.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#include "engine/CPhysicsMeshInfo.h"
#include "engine/CThingPhysicsMeshInfo.h"

CPhysicsMeshObject CTCCameraCollision::GetCameraPhysicsMeshObject() const
{
    CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
    const CThingPhysicsMeshInfo* thingMesh = physics->GetPhysicsMeshInfo();
    const CCameraCollisionDef* def = CameraCollisionDef.operator->();
    const CMeshDataBank* bank = PeekWorld().PeekMeshBank();
    const CPhysicsMeshInfo* info = bank->PeekPhysicsMeshInfo(def->CameraCollisionMesh);
    CPhysicsMeshObject object(info->GetMesh(), physics->GetPosition(), physics->GetRHSet(),
                              thingMesh->RenderSizeX * 0.01f);
    return object;
}
