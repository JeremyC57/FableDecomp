// Leaf: ?GetAsUpperCase@CCharString@@QBE?AV1@XZ
#define FABLE_RETAIL_CCHARSTRING_GETASUPPERCASE
extern "C" int __cdecl toupper(int c);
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
CCharString CCharString::GetAsUpperCase() const
{
    CCharString result(*this);
    result.MakeOwnCopyOfData();
    if (result.PStringData) {
        for (long i = 0; i < result.GetLength(); ++i) {
            const char* p=result.PStringData->Data.PeekData()+i;
            if (*(unsigned char*)p < 0x80)
                { char converted=(char)toupper(*p); const_cast<char*>(result.PStringData->Data.PeekData())[i]=converted; }
        }
    }
    return result;
}