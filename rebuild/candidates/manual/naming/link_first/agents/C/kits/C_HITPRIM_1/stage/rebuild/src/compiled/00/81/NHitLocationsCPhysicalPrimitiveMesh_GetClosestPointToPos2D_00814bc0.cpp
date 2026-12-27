// NHitLocations::CPhysicalPrimitiveMesh::GetClosestPointToPos2D(const CThing&, const C3DVector&, C3DVector&) const -- the position itself
// Leaf: ?GetClosestPointToPos2D@CPhysicalPrimitiveMesh@NHitLocations@@UBE?AVC3DVector@@ABVCThing@@ABV3@AAV3@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814BC0, 27 bytes, slot 10 of the class table 0x0125B9B0.
// Name and access: both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
C3DVector CPhysicalPrimitiveMesh::GetClosestPointToPos2D(const CThing&, const C3DVector& pos, C3DVector&) const
{
    return pos;
}
}
