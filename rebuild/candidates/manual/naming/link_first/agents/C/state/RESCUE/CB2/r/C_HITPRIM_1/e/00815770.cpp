// NHitLocations::CPhysicalPrimitiveMesh::GetFirstIntersectionWithTriangle(const CThing&, const std::vector<C3DVector>&, C3DVector&, C3DVector&, float) const -- sweep the three edges of the triangle, first hit wins
// Leaf: ?GetFirstIntersectionWithTriangle@CPhysicalPrimitiveMesh@NHitLocations@@UBE_NABVCThing@@ABV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@AAVC3DVector@@2M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815770, 174 bytes, slot 8 of the class table 0x0125B9B0.
// Name and access: both PDBs. Callee: GetFirstIntersectionWithFiniteLine through slot 7 (`call [eax+1Ch]`).
// The edges are (2,0), (0,1), (1,2); the loop test is `i != 3` (`jne`), and the hit is copied out only when there is one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
bool CPhysicalPrimitiveMesh::GetFirstIntersectionWithTriangle(const CThing& thing, const std::vector<C3DVector>& triangle,
                                                              C3DVector& position, C3DVector& normal, float radius) const
{
    C3DVector hitPosition;
    C3DVector hitNormal;
    for (long i = 0; i != 3; ++i) {
        if (GetFirstIntersectionWithFiniteLine(thing, triangle[(i + 2) % 3], triangle[(i + 3) % 3], hitPosition, hitNormal, radius)) {
            position = hitPosition;
            normal = hitNormal;
            return true;
        }
    }
    return false;
}
}
