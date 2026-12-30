// CWideString::CWideString() -- the empty wide string: no data, one more living string counted
// Leaf: ??0CWideString@@QAE@XZ
// Flags: /Gr
// Inline-budget: __forceinline on SetString(const wchar_t*, long) -- the constructor 0x0099B6B0, operator= 0x0099B800 and 0x0099B860, operator+= 0x0099B940 and 0x0099B9A0 and Replace 0x0099C1E0 expand it and call AllocStringData 0x0099B3C0 (0x0099B70B, 0x0099BA59). Plain C++ keeps the call of SetString; the constructor is small then and is expanded in operator+ 0x0099BFF0, where Fable.exe calls it. No /d2inlS or /d2inlT value nor a pair of both gives 0x0099B6B0: SetString is called, or UnassignString is, or AllocStringData is expanded too.
// Inline-budget: __forceinline on the constructor CWideStringData(const wchar_t*) (fable_string.h) -- AllocStringData 0x0099B3C0 and MakeOwnCopyOfData 0x0099B560 expand it, as in Fable.exe. Plain C++ calls it in both, and AllocStringData is expanded in six other functions of this file. The header has the mark on the constructor with a length too; nothing in this file changes without that one.
// Inline-budget: __forceinline on CWideStringData::Append(wchar_t) (fable_string.h) -- operator+=(wchar_t) 0x0099B9A0 expands it. Plain C++ calls it there; the function has 74 bytes then and is expanded in operator+ 0x0099C120, where Fable.exe calls it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099AED0, 15 bytes. No callees.
// This is the file of lib_wide_string.cpp: 30 rows, the functions in the order of the source lines of FableWin.pdb. The other 29 rows include it.
//   0x01223DA0 and 0x0122A550, start and end of NullString (line 18)
//   0x0099AED0 constructor (lines 33-39)           0x0099B510 destructor (43-46)                  0x0099B6B0 constructor from a text (51-55)
//   0x0099B720 copy constructor (60-64)            0x0099AF00 operator const wchar_t* (68-78)     0x0099AF10 GetAsCharArray (82-92)
//   0x0099AF20 Contains (102-104)                  0x0099C1E0 Replace (108-130)                   0x0099B7D0 0x0099B800 0x0099B860 operator= (134-158)
//   0x0099AF70 operator< (180-182)
//   0x0099B8D0 0x0099B940 0x0099B9A0 operator+= (204-264)    0x0099B220 GetLength (268-277)    0x0099B240 GetByteLength (281-283)
//   0x0099B070 FindCharPos (287-296)
//   0x0099B560 MakeOwnCopyOfData (517-529)    0x0099B4D0 UnassignString (556-578, body in fable_string.h)
//   0x0099B3C0 AllocStringData (598-615)    0x0099BDB0 GetSubString (630-636)           0x0099BE70 0x0099BF30 0x0099BFF0 0x0099C120 operator+ (819-866)    0x0099B2C0 ToCharString (878-891)
//   0x0099CC40 CWideStringData(const wchar_t*, long) (lib_wide_string.hpp 54, body in fable_string.h)
// /Gr: operator+=(wchar_t) calls std::uninitialized_fill_n 0x005123A0 with its arguments in ecx and edx; the library header names no calling convention for it.
// CWideString::NullChar 0x0129A8E0 (protected static const wchar_t, 2 bytes of 0 in .rdata) is the text of a string without data. It is defined here, as NullString is.
//   Order: in FableWin.exe the read-only data of lib_wide_string.obj start with the L"" of NullString (line 18), NullChar follows at +4; VC7.1 writes them so only when NullString stands first.
// Layout: CWideString is one pointer to a CWideStringData, a basic_string<unsigned short> and the number of its owners at +0xC. NoStrings 0x013BCA20 counts the living strings.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_GETASCHARARRAY_DECL
#define FABLE_RETAIL_CWIDESTRING_GETLENGTH_DECL
#define FABLE_RETAIL_CWIDESTRING_RELATIONAL_PASS32
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_SETSTRING_DECL
#define FABLE_RETAIL_CWIDESTRING_SUBSTRING
#define FABLE_RETAIL_CWIDESTRING_ASSIGNCHAR
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#define FABLE_RETAIL_CWIDESTRINGDATA_APPEND_CHAR
#define FABLE_RETAIL_CWIDESTRING_FILL_PASS32
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_STLP_FILL_CHAR
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include "stlport/fable_containers.h"
#include <wchar.h>

namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }   // 0x0099C990, a row of its own

CWideString CWideString::NullString(L"");      // line 18, 0x013BCA24; the compiler writes 0x01223DA0 and 0x0122A550 for it
const wchar_t CWideString::NullChar = 0;       // 0x0129A8E0

CWideString::CWideString() : PStringData(0)
{
    ++NoStrings;
}

CWideString::~CWideString()
{
    UnassignString();
    --NoStrings;
}

CWideString::CWideString(const wchar_t* string) : PStringData(0)
{
    ++NoStrings;
    SetString(string);
}

CWideString::CWideString(const CWideString& string) : PStringData(0)
{
    ++NoStrings;
    SetString(string);
}

CWideString::operator const wchar_t*() const
{
    return GetAsCharArray();
}

const wchar_t* CWideString::GetAsCharArray() const
{
    return !PStringData ? &NullChar : PStringData->PeekStringData();
}

bool CWideString::Contains(const CWideString& str) const
{
    return wcsstr(GetAsCharArray(), str.GetAsCharArray()) != 0;
}

void CWideString::Replace(const CWideString& What, const CWideString& With)
{   // `prev` is the start of the text not yet copied, `res` the next hit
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

const CWideString& CWideString::operator=(const CWideString& string)
{
    SetString(string);
    return *this;
}

const CWideString& CWideString::operator=(const wchar_t* string)
{
    SetString(string);
    return *this;
}

const CWideString& CWideString::operator=(wchar_t ch)
{
    wchar_t temp_text[2];
    temp_text[0] = ch;
    temp_text[1] = 0;
    SetString(temp_text);
    return *this;
}

bool CWideString::operator<(const CWideString& string) const
{
    return wcscmp(GetAsCharArray(), string.GetAsCharArray()) < 0;
}

const CWideString& CWideString::operator+=(const CWideString& string)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(string, -1);
    } else {
        SetString(string);
    }
    return *this;
}

const CWideString& CWideString::operator+=(const wchar_t* string)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(string, -1);
    } else {
        SetString(string);
    }
    return *this;
}

const CWideString& CWideString::operator+=(wchar_t ch)
{
    if (PStringData) {
        MakeOwnCopyOfData();
        PStringData->Append(ch);
    } else {
        wchar_t t[2];
        t[0] = ch;
        t[1] = 0;
        SetString(t);
    }
    return *this;
}

long CWideString::GetLength() const
{
    return !PStringData ? 0 : PStringData->GetLength();
}

long CWideString::GetByteLength() const
{
    return GetLength() * sizeof(wchar_t);
}

long CWideString::FindCharPos(wchar_t ch) const
{
    const wchar_t* pos = wcschr(GetAsCharArray(), ch);
    if (pos)
        return pos - GetAsCharArray();
    return -1;
}

FABLE_FORCEINLINE void CWideString::SetString(const wchar_t* string, long length)
{
    if (PStringData)
        UnassignString();
    if (!PStringData && string && *string)
        PStringData = AllocStringData(string, length);
}

void CWideString::MakeOwnCopyOfData()
{
    if (PStringData && PStringData->NoRefs > 1) {
        CWideStringData* string_data = AllocStringData(PStringData->PeekStringData(), -1);
        UnassignString();
        PStringData = string_data;
    }
}

CWideStringData* CWideString::AllocStringData(const wchar_t* str, long no_chars)
{
    return no_chars == -1 ? new CWideStringData(str) : new CWideStringData(str, no_chars);
}

CWideString CWideString::GetSubString(unsigned long start, unsigned long end) const
{
    CWideString sub_string;
    sub_string.SetString(GetAsCharArray() + start, end - start);
    return sub_string;
}

CWideString FABLE_FASTCALL operator+(const CWideString& string1, const CWideString& string2)
{
    CWideString result_string(string1);
    result_string += string2;
    return result_string;
}

CWideString FABLE_FASTCALL operator+(const CWideString& string1, const wchar_t* string2)
{
    CWideString result_string(string1);
    result_string += string2;
    return result_string;
}

CWideString FABLE_FASTCALL operator+(const wchar_t* string1, const CWideString& string2)
{
    CWideString result_string(string1);
    result_string += string2;
    return result_string;
}

CWideString FABLE_FASTCALL operator+(const CWideString& string, wchar_t ch)
{
    CWideString result_string(string);
    result_string += ch;
    return result_string;
}

CCharString CWideString::ToCharString() const
{
    std::vector<char> temp(GetLength() + 1);      // `temp`, a std::vector<char>, and `c1` are in FableWin.pdb
    for (long c1 = 0; c1 < GetLength(); ++c1)
        temp[c1] = (char)GetAsCharArray()[c1];
    temp[GetLength()] = 0;
    return CCharString(&temp[0], -1);
}
