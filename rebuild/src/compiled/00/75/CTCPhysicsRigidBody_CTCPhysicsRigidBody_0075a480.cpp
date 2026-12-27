// CTCPhysicsRigidBody::~CTCPhysicsRigidBody() -- deletes the physics mesh info
// Leaf: ??1CTCPhysicsRigidBody@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0075A480, 162 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::~CTCBase 0x00686830.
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
#define FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE
#define FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingPhysicsMeshInfo.h"
#include "engine/CTCPhysicsRigidBody.h"

CTCPhysicsRigidBody::~CTCPhysicsRigidBody()
{
    if (PPhysicsMeshInfo)
        delete PPhysicsMeshInfo;
}
