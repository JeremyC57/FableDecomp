// Leaf: ??H@YI?AVCWideString@@ABV0@PBG@Z
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_DTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#define FABLE_RETAIL_CWIDESTRING_FILL_PASS32
#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }   // 0x0099C990: the landed specialization, declared only

inline const CWideString& CWideString::operator+=(const wchar_t* text)   // 0x0099B940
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

CWideString __fastcall operator+(const CWideString& left, const wchar_t* right)
{
    CWideString result(left);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    result += right;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    return result;
}
