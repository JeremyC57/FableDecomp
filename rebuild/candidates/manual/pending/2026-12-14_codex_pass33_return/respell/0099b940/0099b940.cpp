// Leaf: ??YCWideString@@QAEABV0@PBG@Z
// Flags: /O2 /Oy /W3 /d2inlT60
// Inline-budget: expand the protected SetString text overload in this caller.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

const CWideString& CWideString::operator+=(const wchar_t* text)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(text, -1);
    } else {
        SetString(text);
    }
    return *this;
}
