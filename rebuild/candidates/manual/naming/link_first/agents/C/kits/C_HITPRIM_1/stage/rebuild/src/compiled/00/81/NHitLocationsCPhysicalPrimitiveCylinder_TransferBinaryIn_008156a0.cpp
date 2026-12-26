// NHitLocations::CPhysicalPrimitiveCylinder::TransferBinaryIn(CMemoryDataInputStream&) -- read the name of the dummy object, then the sizes
// Leaf: ?TransferBinaryIn@CPhysicalPrimitiveCylinder@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008156A0, 203 bytes, slot 5 of the class table 0x0125BA4C.
// Name and access: both PDBs. Callees: CDefString::TransferBinaryIn 0x0044FC00, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0;
//   CDataInputStream::Read is expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/NHitLocations_CPhysicalPrimitiveCylinder.h"

namespace NHitLocations {
void CPhysicalPrimitiveCylinder::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    BaseName.TransferBinaryIn(stream);
    Radius = stream.ReadFloat();
    Height = stream.ReadFloat();
}
}
