// CActivateQuestDef::Transfer(CPersistContext&) -- persist ScriptName (a def-string table position) and LoadResources
// Leaf: ?Transfer@CActivateQuestDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B5740, length 124 bytes (virtual, `ret 4`).
// Name: slot 18 of the class table 0x0123C7F4; Ego_r.pdb 0x007B5950, FableWin.pdb 0x026E56B0.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<bool>::TransferBinaryIn 0x00403EB0, CDefString::TransferBinaryIn 0x0044FC00,
//   CDataOutputStream::WriteEBOOL 0x00993E30, CDataOutputStream::WriteSLONG 0x00993EB0.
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
#define FABLE_RETAIL_CACTIVATEQUESTDEF
#define FABLE_RETAIL_CACTIVATEQUESTDEF_RTTI_DECLS
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CActivateQuestDef.h"
#include "engine/CPersistContext.h"

void CActivateQuestDef::Transfer(CPersistContext& context)
{
    context.Transfer(ScriptName);
    context.Transfer(LoadResources);
}
