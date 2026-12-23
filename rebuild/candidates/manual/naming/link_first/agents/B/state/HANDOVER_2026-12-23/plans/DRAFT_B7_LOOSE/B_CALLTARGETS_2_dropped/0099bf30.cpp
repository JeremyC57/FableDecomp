// operator+(const CWideString& left, const unsigned short* right) -- concatenate a CWideString and a wide literal into a new CWideString
// Leaf: ??H@YI?AVCWideString@@ABV0@PBG@Z
// Retail: Fable.exe 0x0099BF30, 177 bytes; FableWin.pdb ??H@YI?AVCWideString@@ABV0@PB_W@Z (wide text spelled `unsigned short`,
//   owner 2026-10-29): a free __fastcall returning CWideString by value (hidden result in ecx, left in edx, right on the
//   stack, `ret 4`). Callees: CWideString::operator+=(const unsigned short*) 0x0099B940, CWideString::UnassignString
//   0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC.
// Shape: `CWideString result(left); result += right; return result;` -- VC7.1 has no NRVO, so the return copies through the
//   inline copy constructor (zero the block, count++, the inline operator= self/same-block tests, the out-of-line
//   UnassignString, share + NoRefs++) and then runs the local's inline destructor (NoRefs--, on zero free the wstring buffer
//   and delete the block, count--). The bodies of the callees are in view (one file in retail, shared engine text in
//   fable_string.h), so the local's address never escapes and its block pointer stays in esi across UnassignString.
// Globals: NoStrings 0x013BCA20 (+1 per constructor, -1 per destructor).
// Layout: CWideStringData = STLport basic_string<unsigned short> {_M_start, _M_finish, _M_end_of_storage} + NoRefs +0xC.
// Model: the shared fable_string.h. The callees are out of line in retail: `#pragma inline_depth(0)` stands round the calls.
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
