// Leaf: ?AddSymbolDirty@CCRCSymbolMap@@QAEXABVCCharString@@J@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CCHARSTRING_GETCRC_BYTELENGTH_PASS27
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CRCSYMBOLMAP_ADDSYMBOL_PASS32
#include "fable_string.h"
#include "engine/CCRCSymbolMap.h"

void CCRCSymbolMap::AddSymbolDirty(const CCharString& name, long value)
{
    if (CheckForDuplicateSymbols)
        NamesUsed.insert(name.GetCRC());
    SLONGMap.Insert(name.GetCRC(), value);
}
