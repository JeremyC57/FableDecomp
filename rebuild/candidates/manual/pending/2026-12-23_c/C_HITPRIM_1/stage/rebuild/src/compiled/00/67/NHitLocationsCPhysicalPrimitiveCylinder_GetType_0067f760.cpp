// NHitLocations::CPhysicalPrimitiveCylinder::GetType() const -- the kind of the primitive
// Leaf: ?GetType@CPhysicalPrimitiveCylinder@NHitLocations@@UBE?AW4EPhysicalPrimitiveType@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067F760, 6 bytes, slot 3 of the class table 0x0125BA4C.
// Name and access: both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {
EPhysicalPrimitiveType CPhysicalPrimitiveCylinder::GetType() const
{
    return PHYSICAL_PRIMITIVE_TYPE_CYLINDER;
}
}
