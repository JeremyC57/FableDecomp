// CTCCameraCollision::GetCameraPhysicsMeshObject() const -- build the camera-collision physics mesh object: the def's physics mesh placed at the thing's physics position and orientation, scaled by the thing's physics radius / 100
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E30A0, length 206 bytes, `ret 4` (hidden result)
// (?GetCameraPhysicsMeshObject@CTCCameraCollision@@QBE?AVCPhysicsMeshObject@@XZ).
// Callees: the thing physics' GetPhysicsMeshInfo (virtual slot 93, +0x174) and orientation getter (slot 72, +0x120; name
// descriptive), CTCBase::PeekWorld() const @ 0x00686A80, the main mesh bank's (world +0x3C) GetPhysicsMeshInfo(long) @ 0x00A24250,
// CPhysicsMeshInfo::GetMesh() const @ 0x00A262B0 (CIVCountedPointer by hidden pointer), CPhysicsMeshObject::CPhysicsMeshObject
// (mesh, position, orientation, scale) @ 0x00A12CC0, the mesh's virtual DeleteThis (slot 1), ~CPhysicsMeshObject @ 0x00A127D0.
// Globals: 0.01f 0x01230A5C. The result's vtable 0x0125D084 = CPhysicsMeshObject.
// Layout = Ego_r.pdb CTCCameraCollision: CameraCollisionDef +0x0C (the def's mesh index at +0x28); CPhysicsMeshObject (landed
// 0x00A12CC0 model: Mesh +4, PositionMatrix +8, Scale +0x38, OO_Scale +0x3C).
// Shape: the def and the mesh bank are named locals (the def held in ebp across GetWorld); the object is a named local copied into the result by the implicit copy constructor (no NRVO): vtable, add-ref'd mesh,
// the matrix as a block, the two scales; the mesh temporary of the constructor call is released by the counted pointer's dtor through
// the pointee's DecRef/GetRefCount release (the long `add eax,4 ; dec ; test ; mov` form).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A24250 ?PeekPhysicsMeshInfo@CMeshDataBank@@QBEPBVCPhysicsMeshInfo@@K@Z (was ?GetPhysicsMeshInfo@CMeshBank@@QAEPAVCPhysicsMeshInfo@@J@Z)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007e30a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
