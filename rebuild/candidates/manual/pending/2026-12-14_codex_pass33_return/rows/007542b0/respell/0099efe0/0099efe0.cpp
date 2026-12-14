// Flags: /O2 /Oy /W3
// Leaf: ??4CCharString@@QAEABV0@PBD@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
const CCharString& CCharString::operator=(const char* text)
{
    if (PStringData) UnassignString();
    if (text && *text) PStringData = new CCharStringData(text);
    return *this;
}
