// CWideString::operator+=(const wchar_t* text) -- append a literal: own the data and append in place, or take a copy of the text when the string is empty
// Leaf: ??YCWideString@@QAEABV0@PBG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099B940. Callees: MakeOwnCopyOfData 0x0099B560, AllocStringData 0x0099B3C0, basic_string::append 0x0099C7E0.
// Pick-any: operator+(const CWideString&, const wchar_t*) 0x0099BF30 needs this body in view, so its object holds an equal copy.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

const CWideString& CWideString::operator+=(const wchar_t* text)
{
    if (PStringData) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        MakeOwnCopyOfData();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        PStringData->Append(text, -1);
    } else {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (text && *text)
            PStringData = AllocStringData(text, -1);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    return *this;
}
