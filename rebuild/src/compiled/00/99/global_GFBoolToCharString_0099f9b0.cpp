// Leaf: ?GFBoolToCharString@@YI?AVCCharString@@_N@Z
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
inline CCharString::CCharString(const char* text, long length)
    : PStringData(0)
{
    ++NoStrings;
    if (PStringData != 0)
        UnassignString();
    if (text != 0 && text[0] != '\0')
        PStringData = AllocStringData(text, length);
}

CCharString __fastcall GFBoolToCharString(bool value)
{
    if (value == true)
        return CCharString("TRUE", -1);
    return CCharString("FALSE", -1);
}