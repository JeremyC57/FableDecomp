// CHighlightItemDef::Transfer(CPersistContext& context) -- persist the highlight item def
// Leaf: ?Transfer@CHighlightItemDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077CE00, 448 bytes (virtual, `ret 4`).
// Name: the class table of CHighlightItemDef (RTTI) has this member at this address; Ego_r.pdb has the same name.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<bool>::TransferBinaryIn 0x00403EB0, CPersistTraits<float>::TransferBinaryIn 0x0040EFB0,
//   CPersistTraits<long>::TransferBinaryIn 0x0040FE60, CDataOutputStream::WriteEBOOL 0x00993E30,
//   CDataOutputStream::WriteSLONG 0x00993EB0, CDataOutputStream::WriteFloat 0x00993EE0.
// Shape: each member runs CPersistContext::Transfer(value) of the shared header, expanded in place: the check, then mode 2 loads through the traits and mode 3 saves.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE
#define FABLE_RETAIL_CHIGHLIGHTITEMDEF
#define FABLE_RETAIL_CHIGHLIGHTITEMDEF_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CHighlightItemDef.h"
#include "engine/CPersistContext.h"

void CHighlightItemDef::Transfer(CPersistContext& context)
{
    context.Transfer(StartAsRunning);
    context.Transfer(ParticleEmitter);
    context.Transfer(PickupParticleEmitter);
    context.Transfer(RotationSpeed);
    context.Transfer(DistanceFromGround);
    context.Transfer(BobTime);
    context.Transfer(BobDistance);
    context.Transfer(StartAsRunningDelay);
}
