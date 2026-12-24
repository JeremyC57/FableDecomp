// std::basic_string<char>::_M_range_initialize<const char*>(const char* first, const char* last, const forward_iterator_tag&) -- STLport range initialiser: allocate last - first + 1 bytes, copy the range, terminate it
// Bounds: int3-after-noreturn row, landed against the N+1 span: int3-after-noreturn: byte-exact over the 89-byte row plus the 0xCC VC7.1 emits after the trailing noreturn _M_throw_length_error call (retail 0x00567329 is that int3); land against the 90-byte span
// Leaf: ??$_M_range_initialize@PBD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXPBD0ABUforward_iterator_tag@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005672D0, 89 bytes, thiscall, `ret 0Ch` (first, last, the empty tag);
//   ends in the noreturn _M_throw_length_error call.
// Identity: the manifest's "std::string::string" is close but not it: the body never zeroes the members and returns
//   the finish pointer, not `this` -- it is the member template the range constructor
//   `basic_string(const _CharT* f, const _CharT* l, const allocator_type&)` forwards to (after `_String_base(a)`),
//   `_M_range_initialize(f, l, forward_iterator_tag())`; ~70 call sites in the CTCHeroOnlineScoreboard TU
//   (0x0055EDFA ...). The retail string is 12 bytes {start, finish, end_of_storage}.
// Instance: the `<const char*>` instance of the STLport 4.6 member template (`basic_string(const char*)` 0x00568440,
//   the CCharString front ends at 0x0055F22E / 0x0055F30E, 0x0083FCE0 (`<PBD>` binding) and ~18 more call here); the byte-identical
//   `<char*>` instance reached from the copy constructor and from `char*` ranges is 0x00567D00.
// Callees: malloc 0x00BFEA0E (allocator<char>::allocate), memmove 0x00BFEAE6 (__copy_trivial),
//   _String_base::_M_throw_length_error 0x00565A30 (noreturn).
// Shape: `n = l - f; _M_allocate_block(n + 1)` -- STLport 4.6's `if (n <= max_size() + 1 && n > 0)` gives the
//   `cmp esi,-1 ; ja` / `test esi,esi ; jbe` pair to the throw --, start = finish = block, end = block + n + 1;
//   `uninitialized_copy` of chars is `__copy_trivial` (`l == f ? result : memmove(result, f, l - f) + (l - f)`, the
//   `last` argument re-read from its slot), then `*finish = 0`.
// Source: an explicit instance of the shared stlport/fable_string.h body (link-first, C_LHNET_2); the row-local string model is gone.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
extern "C" void* __cdecl malloc(unsigned int);                 // 0x00BFEA0E
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template void std::basic_string<char>::_M_range_initialize<const char*>(const char*, const char*, const std::forward_iterator_tag&);
