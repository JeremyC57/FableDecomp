// std::basic_string::_M_assign_dispatch(char* f, char* l, const __false_type&) -- STLport string assign from a char* range: overwrite the existing characters in place, then erase the leftover tail or append the rest of the range
// Leaf: ??$_M_assign_dispatch@PAD@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEAAV01@PAD0ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00569140, length 104 bytes, `ret 0Ch` (thiscall: f, l, the tag reference).
// Callers: 20 sites (0x00561041, 0x005697AF, 0x00569999, LHNetworkLib 0x0083F520.., 0x008F8D8C, 0x0090AFFB): the
//   `assign(first, last)` front end with char* iterators (`_M_assign_dispatch(f, l, _Integral())`).
// Callees: memmove @ 0x00BFEAE6 (char_traits::move inside the inline erase), basic_string::append<char*>(first, last,
//   const forward_iterator_tag&) @ 0x00567400 (landed; out of line here).
// Label: catalog "std::string_InsertRange" is descriptive; the body is STLport 4.x `_M_assign_dispatch`.
// Shape: STLport `_string.h` verbatim: `pointer __cur = _M_start; while (__f != __l && __cur != _M_finish) {
//   _Traits::assign(*__cur, *__f); ++__f; ++__cur; } if (__f == __l) erase(__cur, end()); else append(__f, __l);
//   return *this;` -- erase is inline (`traits::move(first, last, (_M_finish - last) + 1)` with its zero-length test,
//   then `_M_finish -= last - first`; the char _Destroy is empty) and append's forward_iterator_tag temporary is homed in
//   the dead `f` argument slot (`lea edx,[esp+0Ch]`).
// Source: an explicit instance of the shared stlport/fable_string.h body (link-first, C_LHNET_2); the row-local string model is gone.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
extern "C" void* __cdecl malloc(unsigned int);                 // 0x00BFEA0E
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template std::basic_string<char>& std::basic_string<char>::_M_assign_dispatch<char*>(char*, char*, const std::__false_type&);
