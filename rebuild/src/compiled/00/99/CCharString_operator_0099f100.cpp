// Leaf: ??YCCharString@@QAEABV0@PBD@Z
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#include "fable_string.h"
const CCharString& CCharString::operator+=(const char* text)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Data.Append(text);
    } else if (text && *text) {
        PStringData = new CCharStringData(text);
    }
    return *this;
}
