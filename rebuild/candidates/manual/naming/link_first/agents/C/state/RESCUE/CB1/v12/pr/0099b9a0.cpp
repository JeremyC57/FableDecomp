// CWideString::operator+=(wchar_t c) -- append one wide character: copy-on-write then the inline STLport append(1, c) (length check, grow to size + max(size, 1), fill, terminate); an empty string is created from {c, 0} unless c is 0
// Leaf: ??YCWideString@@QAEABV0@G@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099B9A0, 208 bytes incl. padding (ret 4). The body is CWideString's (sibling of the landed operator+=(const CWideString&) 0x0099B8D0).
// Callees: CWideString::MakeOwnCopyOfData @ 0x0099B560, basic_string<wchar_t>::_M_throw_length_error @ 0x0099C550,
//          basic_string<wchar_t>::reserve @ 0x0099C990, uninitialized_fill_n<unsigned short> @ 0x005123A0 (__fastcall:
//          first in ecx, count in edx, &value pushed), CWideString::AllocStringData(const wchar_t*, long) @ 0x0099B3C0.
// Layout: CWideStringData {basic_string<wchar_t> {_M_start, _M_finish, _M_end_of_storage}, NoRefs +0xC}.
// Shape: append copies its character first and its count second (the count lands in the caller's dead character slot,
//          the copy in the frame); the length error is noreturn, so its call is laid out of line.
// Pick-any: operator+(const CWideString&, wchar_t) 0x0099C120 needs this body in view, so its object holds an equal copy.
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
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace std { template<> void basic_string<unsigned short>::reserve(size_type count); }   // 0x0099C990: the landed specialization, declared only

const CWideString& CWideString::operator+=(wchar_t c)
{
    if (PStringData) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        MakeOwnCopyOfData();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        PStringData->Append(c);
    } else {
        wchar_t text[2];
        text[0] = c;
        text[1] = 0;
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
        if (c)
            PStringData = AllocStringData(text, -1);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    }
    return *this;
}
