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

#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

CWideStringData* CWideString::AllocStringData(const wchar_t* text, long length)
{
    return length == -1 ? new CWideStringData(text) : new CWideStringData(text, length);
}

void CWideString::MakeOwnCopyOfData()
{
    if (PStringData && PStringData->NoRefs > 1) {
        CWideStringData* copy = AllocStringData(PStringData->PeekStringData(), -1);
        UnassignString();
        PStringData = copy;
    }
}

CWideString::operator const wchar_t*() const { return GetAsCharArray(); }
CWideString::CWideString() : PStringData(0) { ++NoStrings; }
CWideString::~CWideString() { UnassignString(); --NoStrings; }

const CWideString& CWideString::operator=(const CWideString& other)
{
    SetString(other);
    return *this;
}

const CWideString& CWideString::operator+=(const CWideString& other)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(other, -1);
    } else {
        SetString(other);
    }
    return *this;
}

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
