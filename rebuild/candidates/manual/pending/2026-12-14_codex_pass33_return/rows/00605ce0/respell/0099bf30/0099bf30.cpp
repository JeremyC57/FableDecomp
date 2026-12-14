// Leaf: ??H@YI?AVCWideString@@ABV0@PBG@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_DTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRINGDATA_CTOR_TEXT
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#include <wchar.h>
#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"


// The source-unit text append is visible to this overload in lib_wide_string.
inline const CWideString& CWideString::operator+=(const wchar_t* text)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(text, -1);
    } else if (text && *text) {
        PStringData = AllocStringData(text, -1);
    }
    return *this;
}

CWideString FABLE_FASTCALL operator+(const CWideString& left, const wchar_t* right)
{
    CWideString result(left);
    result += right;
    return result;
}
