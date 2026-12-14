// Flags: /O2 /Oy /W3
// CWideString::Replace, 0099C1E0. BBBLibrary/lib_wide_string.cpp.
// Leaf: ?Replace@CWideString@@QAEXABV1@0@Z
// Inline-budget: AllocStringData and MakeOwnCopyOfData expand the two data constructors.
// The STLport range append expands all three unsigned-short pointer copies.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_DEFAULT_PASS33
#define FABLE_RETAIL_WIDE_DESTROY_PASS33
#define FABLE_RETAIL_WIDE_ASSIGN_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

void CWideString::Replace(const CWideString& What, const CWideString& With)
{
    CWideString ret_str;
    wchar_t* data = const_cast<wchar_t*>(GetAsCharArray());
    wchar_t* what = const_cast<wchar_t*>(What.GetAsCharArray());
    wchar_t* res = data;
    wchar_t* prev = data;
    while (true) {
        res = wcsstr(res, what);
        if (!res) break;
        CWideString temp;
        temp.SetString(prev, res - prev);
        res += wcslen(what);
        ret_str += temp;
        ret_str += With;
        prev = res;
    }
    ret_str += CWideString(prev);
    *this = ret_str;
}
