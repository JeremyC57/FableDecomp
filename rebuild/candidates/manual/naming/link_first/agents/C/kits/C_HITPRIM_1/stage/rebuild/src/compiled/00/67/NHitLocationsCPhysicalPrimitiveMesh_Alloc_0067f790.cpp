// NHitLocations::CPhysicalPrimitiveMesh::Alloc() const -- a new, empty primitive of the same class
// Leaf: ?Alloc@CPhysicalPrimitiveMesh@NHitLocations@@UBEPAVCPhysicalPrimitiveBase@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067F790, 24 bytes, slot 1 of the class table 0x0125B9B0.
// Name and access: both PDBs. Callee: operator new 0x00BFEA1A (4 bytes).
// The default constructor is made by the compiler (both PDBs) and is expanded here: it only stores the class table.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveMesh.h"

namespace NHitLocations {
CPhysicalPrimitiveBase* CPhysicalPrimitiveMesh::Alloc() const
{
    return new CPhysicalPrimitiveMesh;
}
}
