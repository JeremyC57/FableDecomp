// NHitLocations::CPhysicalPrimitiveMesh::IsPosInside(const CThing&, const C3DVector&) const -- returns false
// Leaf: ?IsPosInside@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814BB0, 5 bytes, slot 9 of the class table 0x0125B9B0.
// Name and access: both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
bool CPhysicalPrimitiveMesh::IsPosInside(const CThing&, const C3DVector&) const
{
    return false;
}
}
