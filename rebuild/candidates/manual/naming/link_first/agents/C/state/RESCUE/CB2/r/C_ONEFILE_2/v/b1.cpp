#define FABLE_RETAIL_CWIDESTRING_ASSIGNCHAR
#define TRIAL_SX
#define TRIAL_SS
#define TRIAL_US
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#define FABLE_RETAIL_CWIDESTRING_FILL_PASS32
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>
namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }

CWideString::CWideString() : PStringData(0) { ++NoStrings; }

CWideString::~CWideString() { UnassignString(); --NoStrings; }

CWideString::CWideString(const wchar_t* text) : PStringData(0)
{
    ++NoStrings;
    SetString(text);
}

CWideString::CWideString(const CWideString& other) : PStringData(0)
{
    ++NoStrings;
    SetString(other);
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

const CWideString& CWideString::operator=(const CWideString& other)
{
    SetString(other);
    return *this;
}

const CWideString& CWideString::operator=(const wchar_t* text)
{
    SetString(text);
    return *this;
}

const CWideString& CWideString::operator=(wchar_t c)
{
    wchar_t text[2];
    text[0] = c;
    text[1] = 0;
    SetString(text);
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

const CWideString& CWideString::operator+=(wchar_t c)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(c);
    } else {
        wchar_t text[2];
        text[0] = c;
        text[1] = 0;
        SetString(text);
    }
    return *this;
}

__forceinline void CWideString::SetString(const wchar_t* string, long length)
{
    if (PStringData)
        UnassignString();
    if (!PStringData && string && *string)
        PStringData = AllocStringData(string, length);
}

void CWideString::MakeOwnCopyOfData()
{
    if (PStringData && PStringData->NoRefs > 1) {
        CWideStringData* copy = AllocStringData(PStringData->PeekStringData(), -1);
        UnassignString();
        PStringData = copy;
    }
}

void CWideString::UnassignString()
{
    if (PStringData) {
        CWideStringData* data = PStringData;
        --data->NoRefs;
        if (data->NoRefs <= 0)
            delete PStringData;
        PStringData = 0;
    }
}

CWideStringData* CWideString::AllocStringData(const wchar_t* text, long length)
{
    return length == -1 ? new CWideStringData(text) : new CWideStringData(text, length);
}

CWideString FABLE_FASTCALL operator+(const CWideString& left, const CWideString& right)
{
    CWideString result(left);
    result += right;
    return result;
}

CWideString FABLE_FASTCALL operator+(const CWideString& left, const wchar_t* right)
{
    CWideString result(left);
    result += right;
    return result;
}

CWideString FABLE_FASTCALL operator+(const wchar_t* left, const CWideString& right)
{
    CWideString result(left);
    result += right;
    return result;
}

CWideString FABLE_FASTCALL operator+(const CWideString& left, wchar_t right)
{
    CWideString result(left);
    result += right;
    return result;
}
