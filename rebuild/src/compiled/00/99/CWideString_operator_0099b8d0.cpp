// CWideString::operator+=(const CWideString&) -- append another wide string (copy-on-write, shares when empty)
// Retail: Fable.exe @ 0x0099B8D0, 104 bytes (+int3). PDB ??YCWideString@@QAEABV0@ABV0@@Z
// Callees: CWideString::MakeOwnCopyOfData() 0x0099B560 (label says CCharString; the body works on CWideString),
// STLport basic_string<wchar_t>::_M_append(const wchar_t*, const wchar_t*, const forward_iterator_tag&)
// 0x0099C7E0 (label "CCharString_Insert"). Global: the shared empty wide text L"" 0x0129A8E0.
// Retail CWideStringData (16 bytes): +0x00 basic_string<wchar_t> {_M_start, _M_finish, _M_end_of_storage},
// +0x0C NoRefs.
// Shape: a non-empty string is unshared then appended with the other's text (null-safe inline accessor, inline
// append(s) -> append(s, s + traits::length(s)) -> _M_append whose iterator tag temporary sits in the dead
// parameter slot; the accessor is the null-first ternary);
// an empty string simply shares the other's data block (NoRefs + 1) unless it is itself or empty.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x0099B560
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099b8d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??YCWideString@@QAEABV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED

#define FABLE_RETAIL_WIDE_CONVERT_PASS33
#define FABLE_RETAIL_WIDE_APPEND_PASS33
#include "fable_string.h"
#include "stlport/fable_string_bodies.h"
#include <wchar.h>

namespace {
// Fidelity: scaffolding, not retail. Request the exact overload.
template<class T> struct WideAppend {
    static void Reference() {
        typedef const T& (T::*Member)(const T&);
        (void)static_cast<Member>(&T::operator+=);
    }
};
template struct WideAppend<CWideString>;
}
