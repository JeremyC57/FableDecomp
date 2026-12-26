// NHitLocations::CPhysicalPrimitiveMesh::Init(CPersistContext&, const CCharString&) -- a mesh primitive has no parameters: returns true
// Leaf: ?Init@CPhysicalPrimitiveMesh@NHitLocations@@UAE_NAAVCPersistContext@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814B80, 5 bytes, slot 4 of the class table 0x0125B9B0.
// Name and access: both PDBs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
bool CPhysicalPrimitiveMesh::Init(CPersistContext&, const CCharString&)
{
    return true;
}
}
