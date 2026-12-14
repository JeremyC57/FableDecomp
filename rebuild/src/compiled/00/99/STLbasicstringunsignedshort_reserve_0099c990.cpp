// std::basic_string<unsigned short>::reserve(size_type res_arg) -- move the wide characters into a fresh max(res_arg, size()) + 1 element block, terminate it and free the old block
// Retail: Fable.exe (TLC, VC7.1) @ 0x0099C990, 152 bytes, thiscall `ret 4`.
// Callees: basic_string<unsigned short>::_M_throw_length_error() const @ 0x0099C550 (exceptions-off puts + abort,
// `__declspec(noreturn)`: VC7.1 keeps the call inline before the fall-through), malloc @ 0x00BFEA0E
// (allocator::allocate, null for 0), memmove @ 0x00BFEAE6 (the trivial uninitialized_copy), free @ 0x00BFEA14
// (_M_deallocate_block).
// Callers: append(n, c) 0x0099CB00, push_back 0x0099CC80, CWideString::operator+=(wchar_t) 0x0099B9A0 (landed).
// Label correction: the manifest's "String_ResizeBuffer" is propagated; the body is STLport
// basic_string<unsigned short>::reserve, the wide sibling of the landed basic_string<char>::reserve 0x00777DB0.
// Shape: STLport 4.x verbatim -- `max` by reference (size() spilled to the `push ecx` frame word, n stored back over
// res_arg), the trivial copy is `last == first ? result : memmove(result, first, bytes) + bytes`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0099c990 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?reserve@?$basic_string@GV?$char_traits@G@std@@V?$allocator@G@2@@std@@QAEXI@Z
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

namespace std {
template<>
void basic_string<unsigned short>::reserve(size_type count)
{
    if (count > max_size()) this->_M_throw_length_error();
    size_type n = (max)(count, size()) + 1;
    unsigned short* new_start = this->_M_end_of_storage.allocate(n);
    unsigned short* new_finish = uninitialized_copy(this->_M_start, this->_M_finish, new_start);
    _M_construct_null(new_finish);
    this->_M_deallocate_block();
    this->_M_start = new_start;
    this->_M_finish = new_finish;
    this->_M_end_of_storage._M_data = new_start + n;
}
}
