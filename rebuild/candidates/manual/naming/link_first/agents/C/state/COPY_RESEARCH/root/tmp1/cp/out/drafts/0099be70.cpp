// operator+(const CWideString& left, const CWideString& right) -- concatenate two CWideStrings into a new CWideString
// Copies: UnassignString 0x0099B4D0, AllocStringData 0x0099B3C0, MakeOwnCopyOfData 0x0099B560 and the operator+= are the shared header's texts, equal to their owner rows.
// Leaf: ??H@YI?AVCWideString@@ABV0@0@Z
// Retail: Fable.exe 0x0099BE70, 177 bytes; FableWin.pdb ??H@YI?AVCWideString@@ABV0@0@Z: a free __fastcall returning
//   CWideString by value (hidden result in ecx, left in edx, right on the stack, `ret 4`). Callees: CWideString::operator+=
//   (const CWideString&) 0x0099B8D0, CWideString::UnassignString 0x0099B4D0, free 0x00BFEA14, operator delete 0x00BFE9BC.
//   Re-authors the landed CWideString_AddWideStrings asm.
// Shape: `CWideString result(left); result += right; return result;` -- VC7.1 has no NRVO, so the return copies through the
//   inline copy constructor (zero the block, count++, the inline operator= self/same-block tests, the out-of-line
//   UnassignString, share + NoRefs++) and then runs the local's inline destructor (NoRefs--, on zero free the wstring buffer
//   and delete the block, count--). The address-taking callees (CWideString.cpp) are in view (shared header, pick-any inline) and called, so the local's
//   address never escapes and its block pointer stays in esi across UnassignString (as in the sibling
//   operator+(const unsigned short*, const CWideString&) 0x0099BFF0).
// Globals: NoStrings 0x013BCA20 (+1 per constructor, -1 per destructor).
// Layout: CWideStringData = STLport basic_string<unsigned short> {_M_start, _M_finish, _M_end_of_storage} + NoRefs +0xC.
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_COPYCTOR_INLINE
#define FABLE_RETAIL_CWIDESTRING_DTOR_INLINE
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED
#define FABLE_RETAIL_WIDE_ALLOC_PASS33
#define FABLE_RETAIL_WIDE_COPY_PASS33
#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

CWideString __fastcall operator+(const CWideString& left, const CWideString& right)
{
    CWideString result(left);
    result += right;
    return result;
}
