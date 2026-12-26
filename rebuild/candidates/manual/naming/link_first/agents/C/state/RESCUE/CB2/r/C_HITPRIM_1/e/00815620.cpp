// NHitLocations::CPhysicalPrimitiveSphere::TransferBinaryIn(CMemoryDataInputStream&) -- read the name of the dummy object, then the size
// Leaf: ?TransferBinaryIn@CPhysicalPrimitiveSphere@NHitLocations@@UAEXAAVCMemoryDataInputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00815620, 117 bytes, slot 5 of the class table 0x0125B9FC.
// Name and access: both PDBs. Callees: CDefString::TransferBinaryIn 0x0044FC00, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0;
//   CDataInputStream::Read is expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_COMBATRADIUS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVESPHERE_SHARED_BASE
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_INLINE_DTOR
#define FABLE_RETAIL_NHITLOCATIONS_CPHYSICALPRIMITIVEBASE_IMPLICIT_MEMBERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"

namespace NHitLocations {
void CPhysicalPrimitiveSphere::TransferBinaryIn(CMemoryDataInputStream& stream)
{
    BaseName.TransferBinaryIn(stream);
    Radius = stream.ReadFloat();
}
}
