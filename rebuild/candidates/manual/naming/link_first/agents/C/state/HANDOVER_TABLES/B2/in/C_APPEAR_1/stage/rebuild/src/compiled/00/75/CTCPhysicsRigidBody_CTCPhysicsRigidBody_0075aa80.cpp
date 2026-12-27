// CTCPhysicsRigidBody::CTCPhysicsRigidBody(CThing& thing) -- no physics mesh, no collisions, no vertices
// Leaf: ??0CTCPhysicsRigidBody@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075AA80, 111 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCPhysicsBase::CTCPhysicsBase 0x006B0730.
// Class table: 0x0126996C.
#define FABLE_RETAIL_CTHINGPHYSICSMESHINFO
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSRIGIDBODY
#define FABLE_RETAIL_CTCPHYSICSRIGIDBODY_BODY
#define FABLE_RETAIL_VT_CTCPHYSICSRIGIDBODY
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS
#define FABLE_RETAIL_CTCPHYSICSBASE_ORIGINAL_CTOR_PASS23
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingPhysicsMeshInfo.h"
#include "engine/CTCPhysicsRigidBody.h"

CTCPhysicsRigidBody::CTCPhysicsRigidBody(CThing& thing)
    : CTCPhysicsBase(thing)
{
    PPhysicsMeshInfo = 0;
}
