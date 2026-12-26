// NHitLocations::CPhysicalPrimitiveCylinder::TransferBinaryOut(CDataOutputStream&) const -- write the name of the dummy object, then the sizes
// Leaf: ?TransferBinaryOut@CPhysicalPrimitiveCylinder@NHitLocations@@UBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815010, 46 bytes, slot 6 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0.
// CDefString::TransferBinaryOut is expanded here.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDataOutputStream.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {
void CPhysicalPrimitiveCylinder::TransferBinaryOut(CDataOutputStream& stream) const
{
    BaseName.TransferBinaryOut(stream);
    stream.WriteFloat(Radius);
    stream.WriteFloat(Height);
}
}
