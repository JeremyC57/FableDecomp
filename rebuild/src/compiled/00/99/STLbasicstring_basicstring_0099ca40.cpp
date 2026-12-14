// std::basic_string::basic_string(const unsigned short* s, unsigned int n, const allocator& a) -- STLport wide-string constructor from a character pointer and a count: empty base, then allocate and copy [s, s + n) with a terminator
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099CA40, 44 bytes, thiscall, `ret 0xC`.
// Identity: STLport 4.x basic_string<unsigned short>(const _CharT* s, size_type n, const allocator_type& a) -- the
//   (pointer, count) constructor that the landed CWideString::AllocStringData 0x0099B3C0 inlines into its
//   (text, length) arm; this out-of-line COMDAT has no direct caller in the image (xref: 0 calls / 0 references).
// Callees: basic_string<unsigned short>::_M_range_initialize(const unsigned short*, const unsigned short*,
//   const forward_iterator_tag&) 0x0099C670 (landed; `ret 0xC`).
// Layout: STLport basic_string = _String_base { _M_start +0, _M_finish +4, _M_end_of_storage (alloc proxy) +8 }.
// Shape: STLport verbatim `basic_string(const _CharT* __s, size_type __n, const allocator_type& __a =
//   allocator_type()) : _String_base<_CharT,_Alloc>(__a) { _M_range_initialize(__s, __s + __n); }` -- the three zero
//   stores, then the pointer-iterator dispatch's empty random_access_iterator_tag temporary is homed in the `s`
//   argument slot (`lea eax,[esp+8]`, pushed first), s is reloaded after the push and the end is `s + n*2`.
// Label correction: catalogued as `vector<long>::vector<int>` (propagated); the body is the STLport wide
//   basic_string (pointer, count) constructor.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099ca40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAE@PBGIABV?$allocator@G@1@@Z
// Flags: /O2 /Oy /W3
// Descriptive: the unsigned-short specialization follows the STLport declaration and the wide string callers.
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

template std::basic_string<unsigned short>::basic_string(const unsigned short*, size_type, const allocator_type&);
