// NHitLocations::CPhysicalPrimitiveSphere::Alloc() const -- a new, empty primitive of the same class
// Leaf: ?Alloc@CPhysicalPrimitiveSphere@NHitLocations@@UBEPAVCPhysicalPrimitiveBase@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067FDB0, 31 bytes, slot 1 of the class table 0x0125B9FC.
// Name and access: both PDBs. Callee: operator new 0x00BFEA1A (12 bytes).
// The default constructor is made by the compiler (both PDBs) and is expanded here: it stores the class table and
//   constructs `BaseName` (index -1); the sizes are not set.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATRADIUS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"

namespace NHitLocations {
CPhysicalPrimitiveBase* CPhysicalPrimitiveSphere::Alloc() const
{
    return new CPhysicalPrimitiveSphere;
}
}
