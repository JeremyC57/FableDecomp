// Leaf: ??4CCharString@@QAEABV0@D@Z
// CCharString::operator=(char) -- assign a one-character string: a two-byte buffer {c, 0} is built on the
// stack (VC7.1 homes it in the dead argument slot once c lives in bl) and handed to the block constructor.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099F040, length 89 bytes.
// Callees: CCharString::UnassignString @ 0x0099E9B0, operator new @ 0x00BFEA1A (null-checked),
// CBasicString<char>::CBasicString(const char*) @ 0x009A0590. A NUL character leaves the string unassigned.
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_ASSIGN_CHAR
#include "fable_string.h"

const CCharString& CCharString::operator=(char c)
{
    char text[2];
    text[0] = c;
    text[1] = '\0';
    if (PStringData != 0)
        UnassignString();
    if (c != '\0')
        PStringData = new CCharStringData(text);
    return *this;
}