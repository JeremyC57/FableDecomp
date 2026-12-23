// operator+(const wchar_t* left, const CWideString& right) -- concatenate a wide literal and a CWideString into a new CWideString
// Leaf: ??H@YI?AVCWideString@@PBGABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099BFF0, 134 bytes. FableWin.pdb ??H@YI?AVCWideString@@PB_WABV0@@Z: a free
// `__fastcall` returning CWideString by value (hidden result pointer in ecx, left in edx, right on the stack, `ret 4`).
// Callees: CWideString(const wchar_t*) @ 0x0099B6B0, CWideString::operator+=(const CWideString&) @ 0x0099B8D0,
// CWideString::UnassignString() @ 0x0099B4D0 (out of line inside the inlined copy), free @ 0x00BFEA14 (the STLport
// wstring buffer), operator delete @ 0x00BFE9BC (the 16-byte data block).
// Globals: NoStrings @ 0x013BCA20 (+1 per constructor, -1 per destructor).
// Shape: `CWideString result(left); result += right; return result;` -- VC7.1 has no NRVO, so the return copies
// through the inline copy constructor (zero the block, count++, the inline operator= self/same-block tests, the
// out-of-line UnassignString, share + NoRefs++) and then runs the local's inline destructor (NoRefs--, on zero free the
// wstring buffer and delete the block, count--). Retail loads the local's block pointer once (esi) and keeps it across
// UnassignString: that needs the bodies of the address-taking callees in view (one file in retail; fable_string.h).
// Layout: CWideStringData = STLport basic_string<wchar_t> {_M_start, _M_finish, _M_end_of_storage} + NoRefs +0xC.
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
#define FABLE_RETAIL_WIDE_LITERAL_PASS33
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }   // 0x0099C990: the landed specialization, declared only

CWideString __fastcall operator+(const wchar_t* left, const CWideString& right)
{
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    CWideString result(left);
    result += right;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    return result;
}
