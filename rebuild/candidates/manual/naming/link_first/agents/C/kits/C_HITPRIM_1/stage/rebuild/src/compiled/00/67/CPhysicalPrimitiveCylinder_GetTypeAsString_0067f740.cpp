// NHitLocations::CPhysicalPrimitiveCylinder::GetToken() const -- the class name as a CCharString
// Leaf: ?GetToken@CPhysicalPrimitiveCylinder@NHitLocations@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067F740, 25 bytes, slot 2 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {
CCharString CPhysicalPrimitiveCylinder::GetToken() const
{
    return CCharString("CPhysicalPrimitiveCylinder", -1);
}
}
