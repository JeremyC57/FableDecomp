// std::basic_string::assign(const char* f, const char* l) -- STLport range assign: overwrite in place and erase the tail when the range fits, else overwrite size() bytes and append the rest
// Leaf: ?assign@?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBD0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005693B0, 151 bytes, thiscall `ret 8`, returns *this. Callers include the
//   transaction constructor 0x00569C50 (three `= ""` assignments: push lit ; push lit). The catalog label
//   "Vector_Insert" is descriptive.
// Callees: memmove @ 0x00BFEAE6 (char_traits::move inside erase), basic_string<char>::append<const char*>(const char*,
//   const char*, const forward_iterator_tag&) @ 0x00567D60 (the `<const char*>` instance of the STLport member template;
//   the byte-identical 0x00567400 is the `<char*>` instance, not a second TU copy: retail has no ICF and one symbol's
//   COMDAT copies fold).
// Instance: the STLport 4.6 class template as written (`basic_string<_CharT,_Traits,_Alloc>` over `_String_base`,
//   `char_traits<char>` a class): `assign(const _CharT*, const _CharT*)` is the non-template member, and its
//   `append(__f + size(), __l)` deduces `const char*`, binding `??$append@PBD@...` 0x00567D60.
// Layout: STLport basic_string<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// Shape: STLport 4.x `assign(const _CharT*, const _CharT*)` verbatim: `n = l - f; if ((size_type)n <= size())
//   { _Traits::copy(_M_start, f, n); erase(begin() + n, end()); } else { _Traits::copy(_M_start, f, size());
//   append(f + size(), l); }`. The traits copy/move are `n == 0 ? s1 : memcpy/memmove(..)` (the memcpy is the
//   /Oi `rep movsd ; rep movsb` intrinsic, the zero tests stay); erase moves the terminator with
//   `(finish - last) + 1` (not folded); append dispatches to the forward-iterator overload, whose tag
//   temporary takes the dead `l` argument slot.
// Source: an explicit instance of the shared stlport/fable_string.h body (link-first, C_LHNET_2); the row-local string model is gone.
#include <string.h>
#pragma intrinsic(memcpy, strlen)
extern "C" void* __cdecl malloc(unsigned int);                 // 0x00BFEA0E
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#include "stlport/fable_string.h"
#include "stlport/fable_string_bodies.h"

template std::basic_string<char>& std::basic_string<char>::assign(const char*, const char*);
