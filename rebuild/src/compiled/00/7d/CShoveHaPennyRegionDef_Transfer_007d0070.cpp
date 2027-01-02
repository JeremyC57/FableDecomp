// CShoveHaPennyRegionDef::Transfer(CPersistContext& context) -- persist the region's Start and Score floats (empty CRC keys), load through the float traits, save through WriteFloat
// Leaf: ?Transfer@CShoveHaPennyRegionDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007D0070, length 125 bytes (virtual, `ret 4`).
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<float>::TransferBinaryIn 0x0040EFB0, CDataOutputStream::WriteFloat 0x00993EE0.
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CShoveHaPennyRegionDef.h"
#include "engine/CPersistContext.h"

void CShoveHaPennyRegionDef::Transfer(CPersistContext& context)
{
    context.Transfer(Start);
    context.Transfer(Score);
}
