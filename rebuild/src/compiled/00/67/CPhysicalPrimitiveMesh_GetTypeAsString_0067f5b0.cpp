// NHitLocations::CPhysicalPrimitiveMesh::GetToken() const -- the class name as a CCharString
// Leaf: ?GetToken@CPhysicalPrimitiveMesh@NHitLocations@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067F5B0, 25 bytes, slot 2 of the class table 0x0125B9B0.
// Name and access: both PDBs. Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
CCharString CPhysicalPrimitiveMesh::GetToken() const
{
    return CCharString("CPhysicalPrimitiveMesh", -1);
}
}
