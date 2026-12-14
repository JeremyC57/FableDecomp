// std::basic_string<unsigned short>::append(size_type n, unsigned short c) -- append n copies of c (length check, grow to size + max(size, n), fill, terminate)
// Bounds: int3-after-noreturn row: RELOCATION_MATCH against the 145-byte row read straight from Fable.exe (byte 144 is the 0xCC VC7.1 emits after the final noreturn _M_throw_length_error call; the chunk row and q.py strip it as padding). Land against an N+1 oracle row (GOTCHAS: int3-after-noreturn rows).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099CB00, 144 bytes, thiscall `ret 8`, returns *this. The function ends in the
// noreturn length-error call.
// Callees: basic_string<unsigned short>::reserve @ 0x0099C990, uninitialized_fill_n<unsigned short*, unsigned int,
// unsigned short> @ 0x005123A0 (an out-of-line /Gr copy: first in ecx, count in edx, &value pushed, `ret 4`),
// basic_string<unsigned short>::_M_throw_length_error() const @ 0x0099C550 (noreturn, laid out of line at the end).
// Callers: basic_string<unsigned short>::resize 0x0099CD60 (landed). The landed CWideString::operator+=(wchar_t)
// 0x0099B9A0 holds the same body inlined for n = 1.
// Label correction: the manifest's "std_vector_resize" is propagated; the body is STLport basic_string::append(n, c).
// Shape: STLport 4.x verbatim -- `max` by reference over size() (spilled to the `push ecx` frame word) and n's own
// argument slot; the fill reads c through its argument slot; _M_construct_null(_M_finish + n) then
// `_Traits::assign(*end(), c)` re-read _M_finish after the fill call.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099cb00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?append@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEAAV12@IG@Z
// Flags: /O2 /Oy /W3
// Descriptive: STLport wide specialization with class char_traits and allocator.
#define FABLE_RETAIL_WIDE_APPEND_LENGTH_ERROR_PASS33
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_SPRINTF_ORIGINAL
#define FABLE_RETAIL_CWIDESTRING_MAKEOWNCOPYOFDATA
#define FABLE_RETAIL_WIDE_LENGTH_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCHAR
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#include "fable_string.h"

namespace std {
template<class C,class T,class A>
basic_string<C,T,A>& basic_string<C,T,A>::append(size_type count, C value)
{
    if (count > max_size() || size() > max_size() - count)
        this->_M_throw_length_error();
    if (size() + count > capacity())
        reserve(size() + (max)(size(), count));
    if (count > 0) {
        uninitialized_fill_n(this->_M_finish + 1, count - 1, value);
        _M_construct_null(this->_M_finish + count);
        T::assign(*end(), value);
        this->_M_finish += count;
    }
    return *this;
}

template basic_string<unsigned short>& basic_string<unsigned short>::append(size_type, unsigned short);
}
