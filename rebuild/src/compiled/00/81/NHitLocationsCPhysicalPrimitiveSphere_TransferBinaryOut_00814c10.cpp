// NHitLocations::CPhysicalPrimitiveSphere::TransferBinaryOut(CDataOutputStream&) const -- write the name of the dummy object, then the size
// Leaf: ?TransferBinaryOut@CPhysicalPrimitiveSphere@NHitLocations@@UBEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00814C10, 35 bytes, slot 6 of the class table 0x0125B9FC.
// Name and access: both PDBs. Callees: CDataOutputStream::WriteSLONG 0x00993EB0, WriteFloat 0x00993EE0.
// CDefString::TransferBinaryOut is expanded here.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_CCHARSTRING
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
#include "engine/CDataOutputStream.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NHitLocations_CPhysicalPrimitiveSphere.h"

namespace NHitLocations {
void CPhysicalPrimitiveSphere::TransferBinaryOut(CDataOutputStream& stream) const
{
    BaseName.TransferBinaryOut(stream);
    stream.WriteFloat(Radius);
}
}
