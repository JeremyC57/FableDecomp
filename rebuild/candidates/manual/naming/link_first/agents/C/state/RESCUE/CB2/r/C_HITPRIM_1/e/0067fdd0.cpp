// NHitLocations::CPhysicalPrimitiveCylinder::Alloc() const -- a new, empty primitive of the same class
// Leaf: ?Alloc@CPhysicalPrimitiveCylinder@NHitLocations@@UBEPAVCPhysicalPrimitiveBase@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067FDD0, 31 bytes, slot 1 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callee: operator new 0x00BFEA1A (16 bytes).
// The default constructor is made by the compiler (both PDBs) and is expanded here: it stores the class table and
//   constructs `BaseName` (index -1); the sizes are not set.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {
CPhysicalPrimitiveBase* CPhysicalPrimitiveCylinder::Alloc() const
{
    return new CPhysicalPrimitiveCylinder;
}
}
