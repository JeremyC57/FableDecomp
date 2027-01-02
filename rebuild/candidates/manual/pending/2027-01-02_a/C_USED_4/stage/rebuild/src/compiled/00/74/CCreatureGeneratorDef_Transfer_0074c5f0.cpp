// CCreatureGeneratorDef::Transfer(CPersistContext&) -- persist RandomEffects (vector<long>), RandomSoundCriteria (def string), SecondsBetweenEffects and SecondsBetweenSoundEffects
// Leaf: ?Transfer@CCreatureGeneratorDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074C5F0, length 216 bytes (+ int3 padding), virtual, `ret 4`.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<long>::TransferBinaryIn 0x0040FE60, CDefString::TransferBinaryIn 0x0044FC00,
//   GFSerialiseVectorBinaryOut<long> 0x00466A75, GFSerialiseVectorBinaryIn<long> 0x00466AA7,
//   CDataOutputStream::WriteSLONG 0x00993EB0.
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
#define FABLE_RETAIL_CCREATUREGENERATORDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CCreatureGeneratorDef.h"
#include "engine/CPersistContext.h"

void CCreatureGeneratorDef::Transfer(CPersistContext& context)
{
    context.TransferVector(RandomEffects);
    context.Transfer(RandomSoundCriteria);
    context.Transfer(SecondsBetweenEffects);
    context.Transfer(SecondsBetweenSoundEffects);
}
