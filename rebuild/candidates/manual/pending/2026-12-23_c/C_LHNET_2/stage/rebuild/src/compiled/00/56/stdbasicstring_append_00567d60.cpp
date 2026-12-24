// std::basic_string<char>::append<const char*>(const char* first, const char* last, const forward_iterator_tag&) -- STLport range append: grow into a fresh size+max(size, n)+1 block when the range does not fit, else copy it after the old end and move the terminator
// Leaf: ??$append@PBD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEAAV01@PBD0ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567D60, 281 bytes (the int3 VC7.1 emits after the final noreturn call included), `ret 0Ch` (returns *this).
// Identity: the STLport 4.6 member template `basic_string<char>::append(_ForwardIter, _ForwardIter, const
//   forward_iterator_tag&)` for `const char*` (landed before as the descriptive CNetString_Retail::Append; the
//   catalog/manifest "CTCElectrocutedEffect::ReplaceString" was propagated). The byte-identical `<char*>` instance is
//   0x00567400. `const char*` ranges reach here: `append(const char*)` / `operator+=(const char*)` (the HTTP header code
//   0x0083FC4B / 0x0083FC63), operator+(string, const char*)'s literal half 0x00841BF2, and the non-template STLport
//   `assign(const char*, const char*)` 0x005693B0's `append(__f + size(), __l)`. Landed 0x00841B70 binds
//   `??$append@PBD@...` here.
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

template std::basic_string<char>& std::basic_string<char>::append<const char*>(const char*, const char*, const std::forward_iterator_tag&);
