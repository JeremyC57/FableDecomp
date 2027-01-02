// CActionUseDef::Transfer(CPersistContext&) -- persist AnimationGroup (a def-string table position), SnapToActionPoint, IgnoreActionPoints and TutorialCategory
// Leaf: ?Transfer@CActionUseDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006773F0, length 232 bytes (virtual, `ret 4`).
// Name: slot 18 of the class table 0x0123200C; Ego_r.pdb 0x006A9440, FableWin.pdb 0x01FEE5E0.
// Callees: CPersistContext::CheckCRC 0x00404500 with the empty key 0x0122D70E,
//   CPersistTraits<bool>::TransferBinaryIn 0x00403EB0, CPersistTraits<ETutorialCategory>::TransferBinaryIn 0x0040FEF0,
//   CDefString::TransferBinaryIn 0x0044FC00, CDataOutputStream::WriteEBOOL 0x00993E30,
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
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_CACTIONUSEDEF_TUTORIAL_CATEGORY_PASS33
#define FABLE_RETAIL_CACTIONUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CACTIONUSEDEF_MEMBER_TYPES
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_SIZE_ETUTORIALCATEGORY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CActionUseDef.h"
#include "engine/CPersistContext.h"

void CActionUseDef::Transfer(CPersistContext& context)
{
    context.Transfer(AnimationGroup);
    context.Transfer(SnapToActionPoint);
    context.Transfer(IgnoreActionPoints);
    context.Transfer(TutorialCategory);
}
