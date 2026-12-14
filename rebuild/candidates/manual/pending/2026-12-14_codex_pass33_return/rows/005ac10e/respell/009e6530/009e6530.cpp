// Flags: /O2 /Oy /W3
// Leaf: ?FastCompare@CCharString@@QBE_NABV1@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CCHARSTRING_FAST_LESS_THAN_PASS33
#include "fable_string.h"
bool CCharString::FastCompare(const CCharString& other) const
{
    if (PStringData == other.PStringData) return false;
    if (!PStringData) return true;
    if (!other.PStringData) return false;
    return PStringData->Data.FastLessThan(other.PStringData->Data);
}
