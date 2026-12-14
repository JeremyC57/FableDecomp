// Leaf: ??0CHeroSoulsCreatureDef@@QAE@XZ
// Flags: /O2 /Oy /W3
// Inline-budget: inline_depth(1) on the out-of-class base definition expands one level at
// the derived site, retaining CDefClassBase() there. Default depth folds through to CResource.
// Keep it below the derived constructor so the sub-definition deleting destructor uses normal depth.
// The 52-byte type has two default-constructed strings. NumCreatures is assigned later.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#include "engine/CHeroSoulsCreatureDef.h"

CHeroSoulsCreatureDef::CHeroSoulsCreatureDef()
{
}
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
inline CSubDefClassBase::CSubDefClassBase() {}
#ifdef _MSC_VER
#pragma inline_depth()
#endif
