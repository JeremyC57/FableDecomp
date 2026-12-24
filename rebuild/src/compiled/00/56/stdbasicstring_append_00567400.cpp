// std::basic_string<char>::append<char*>(char* first, char* last, const forward_iterator_tag&) -- STLport range append: grow into a fresh size+max(size, n)+1 block when the range does not fit, else copy it after the old end and move the terminator
// Leaf: ??$append@PAD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEAAV01@PAD0ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00567400, 281 bytes (the int3 VC7.1 emits after the final noreturn call included), `ret 0Ch`.
// Identity: the STLport 4.6 member template `basic_string<char>::append(_ForwardIter, _ForwardIter, const
//   forward_iterator_tag&)` for `char*` (catalogued first as the propagated "CTCElectrocutedEffect::InsertStringRange",
//   then as the un-instanced "std::basic_string<char>::append" with a `<const char*>` explicit instantiation). The two
//   byte-identical retail bodies are the two iterator instances: `append(const basic_string&)` forwards
//   `(__s._M_start, __s._M_finish)` (char*), so operator+(string, string) 0x00569690 calls here twice, operator+(string,
//   const char*) 0x00841B70 calls here for its string half and 0x00567D60 for its `const char*` half, and
//   `_M_assign_dispatch<char*>` 0x00569140 appends here; the non-template `assign(const char*, const char*)` 0x005693B0
//   appends through the `<const char*>` instance 0x00567D60. Landed 0x00841B70 / 0x00569140 / 0x0083FCE0 already bind
//   `??$append@PAD@...` (or `_M_append@PAD`) here and `??$append@PBD@...` at 0x00567D60.
// Callees: malloc 0x00BFEA0E (allocator<char>::allocate, null for 0), memmove 0x00BFEAE6 (__ucopy_trivial),
//   free 0x00BFEA14 (_M_deallocate_block), _String_base<char>::_M_throw_length_error() const 0x00565A30 (the exceptions-off
//   puts("basic_string"); abort(), called through `this`; never returns).
// Layout: STLport _String_base<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: the STLport 4.6 source as written: size()/max_size()/capacity() inline, `(max)(old, n)` through references
//   (the `lea ecx,[esp+..]` pick between the spilled size and the reused argument slot), __ucopy_trivial's
//   `last == first ? result : memmove(..) + n` for both copies (the second test folds away against the outer
//   `first != last`), _M_construct_null as a byte store; the length error is `__declspec(noreturn)`.
// Source: an explicit instance of the shared stlport/fable_string.h body (link-first, C_LHNET_2); the row-local string model is gone.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
extern "C" void* __cdecl malloc(unsigned int);                 // 0x00BFEA0E
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template std::basic_string<char>& std::basic_string<char>::append<char*>(char*, char*, const std::forward_iterator_tag&);
