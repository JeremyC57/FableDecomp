// COverheadDisplayDef::Transfer(CPersistContext&) -- persist the three overhead-display switches (damage, repair, renown)
// Leaf: ?Transfer@COverheadDisplayDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B7D20, 184 bytes (+ int3 padding; virtual, `ret 4`).
// Name: the class table of COverheadDisplayDef (RTTI) has this member at this address.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<bool>::TransferBinaryIn 0x00403EB0, CDataOutputStream::WriteEBOOL 0x00993E30.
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
#define FABLE_RETAIL_COVERHEADDISPLAYDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/COverheadDisplayDef.h"
#include "engine/CPersistContext.h"

void COverheadDisplayDef::Transfer(CPersistContext& context)
{
    context.Transfer(DisplayDamage);
    context.Transfer(DisplayRepair);
    context.Transfer(DisplayRenown);
}
